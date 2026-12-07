/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// The Fish Drying Rack (FUTURE_IDEAS F21): an A-frame of long sticks lashed with
// rope, with six fillet slots, GebDryingRackA-F, three on each side (CfgSlots in
// data/tools/config.cpp; the fillets list them in inventorySlot[] in
// data/fish/config.cpp).
//
// Raw fillets hung on a rack standing in the world dry to the DRIED food stage
// without a fire, the way vanilla's smoking slots dry them (Cooking.SmokeItem):
// a server timer adds progress while rain and snowfall stay at or below
// DryingRackSettings.StallThreshold, faster in wind, and after MinutesToDry
// calls ChangeFoodStage(DRIED). While the weather lets them dry, fillets on the
// rack don't rot (Edible_Base.ProcessDecay in geb_ediblebase.c); in rain or
// snow they decay as usual. Progress is kept per slot through restarts and
// starts over when a fillet is taken off.
//
// The rack is set up like vanilla's shelter: its kit (geb_FishDryingRackKit,
// below) is placed with the hologram, which shows the rack itself; the kit
// becomes a site staked out where the rack will stand (geb_FishDryingRackSite),
// the site takes six long sticks, and "Assemble drying rack" builds the rack in
// its place (Cole, 2026-10-29). Once built it stays there: it can't be picked
// up, carried or put in any inventory (Cole, 2026-10-14). Dismantled, it turns
// back into the kit and its sticks (GebDismantle).
class geb_FishDryingRack : ItemBase {

	static const int GEB_DRY_SLOTS = 6;
	// Seconds between drying ticks on the server.
	static const float GEB_DRY_TICK = 10.0;
	// Saved in front of the rack's drying progress. Raise it when the saved
	// layout changes, and keep reading the layouts before it.
	static const int GEB_DRY_STORAGE_VERSION = 1;

	// Drying progress per slot (A-F), 0 to 1. Server only.
	protected ref array<float> m_GebDryProgress;
	protected ref Timer m_GebDryTimer;

	void geb_FishDryingRack() {
		m_GebDryProgress = new array<float>();
		for (int i = 0; i < GEB_DRY_SLOTS; i++)
			m_GebDryProgress.Insert(0);
	}

	// "GebDryingRackA" .. "GebDryingRackF".
	static string GebSlotName(int index) {
		string letters = "ABCDEF";
		return "GebDryingRack" + letters.Substring(index, 1);
	}

	// The rack's slot index for a slot id, -1 for any other slot.
	static int GebSlotIndex(int slotId) {
		for (int i = 0; i < GEB_DRY_SLOTS; i++) {
			if (InventorySlots.GetSlotIdFromString(GebSlotName(i)) == slotId)
				return i;
		}
		return -1;
	}

	// How a fillet model hangs. The slot proxy holds vanilla's mackerel fillet
	// by its tail; every other model is turned about its own X axis (turn), then
	// its own Z axis (yaw), in degrees, then shifted along its own X, Y and Z (in
	// metres) until its tail tip sits on the twine loop. The numbers are measured
	// on the models. A fillet on any other model isn't taken: it would hang the
	// wrong way (the lobster tails and claws and the crab legs have their own).
	static bool GebHangPose(EntityAI item, out float turn, out float yaw, out vector shift) {
		turn = 0;
		yaw = 0;
		shift = vector.Zero;
		if (!item)
			return false;
		string model;
		g_Game.ConfigGetText("CfgVehicles " + item.GetType() + " model", model);
		model.ToLower();
		if (model.Contains("mackerel_fillet"))
			return true;
		if (model.Contains("carp_fillet")) {
			turn = 180;
			shift = Vector(0.0146, 0.0081, 0.0205);
			return true;
		}
		if (model.Contains("steelhead_trout_fillet")) {
			shift = Vector(-0.0068, -0.0071, -0.0267);
			return true;
		}
		if (model.Contains("walleye_pollock_fillet")) {
			shift = Vector(-0.0099, 0.0040, -0.0030);
			return true;
		}
		// ---- Catfish-model fillets: BEGIN ----
		// Vanilla's DayZ 1.30 CatfishFilletMeat and the mod's fillets on its model
		// lie along their Y axis: a quarter turn stands them up, a half turn about
		// the vertical shows the flesh side like the others. Delete this block, and
		// the CatfishFilletMeat block in data/fish/config.cpp, to take them off.
		if (model.Contains("catfish_fillet")) {
			turn = -90;
			yaw = 180;
			shift = Vector(-0.0289, -0.0086, 0.0288);
			return true;
		}
		// ---- Catfish-model fillets: END ----
		return false;
	}

	// An animation phase for an angle: one full turn per phase.
	static float GebTurnPhase(float degrees) {
		float phase = degrees / 360.0;
		while (phase < 0)
			phase += 1.0;
		return phase;
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId) {
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;

		// Only a rack standing in the world takes fillets, as with the fish
		// mounts: vanilla's take action looks for a free spot through everything
		// the player carries, slots included.
		if (GetHierarchyParent())
			return false;

		if (IsRuined())
			return false;

		Edible_Base food = Edible_Base.Cast(attachment);
		if (!food || food.IsRuined())
			return false;
		if (food.HasFoodStage() && food.GetFoodStageType() == FoodStageType.ROTTEN)
			return false;

		float turn;
		float yaw;
		vector shift;
		return GebHangPose(attachment, turn, yaw, shift);
	}

	override void EEInit() {
		super.EEInit();
		GebStartDrying();
	}

	override void EEDelete(EntityAI parent) {
		if (m_GebDryTimer)
			m_GebDryTimer.Stop();
		super.EEDelete(parent);
	}

	// Runs on the server and on every client that sees the fillet, so each side
	// poses it from the same table (the fish mounts do the same).
	override void EEItemAttached(EntityAI item, string slot_name) {
		super.EEItemAttached(item, slot_name);
		int index = GebSlotIndex(InventorySlots.GetSlotIdFromString(slot_name));
		if (index < 0)
			return;
		GebPoseFillet(index, item);
		GebStartDrying();
	}

	// A fillet taken off starts over the next time it is hung. Attachments
	// coming back after a restart only attach, so saved progress survives.
	override void EEItemDetached(EntityAI item, string slot_name) {
		super.EEItemDetached(item, slot_name);
		int index = GebSlotIndex(InventorySlots.GetSlotIdFromString(slot_name));
		if (index < 0)
			return;
		m_GebDryProgress[index] = 0;
		GebPoseFillet(index, null);
	}

	// Covers a load order where the rack's own state arrives after its fillets.
	override void AfterStoreLoad() {
		super.AfterStoreLoad();
		for (int i = 0; i < GEB_DRY_SLOTS; i++)
			GebPoseFillet(i, GebFilletAt(i));
		GebStartDrying();
	}

	override void OnStoreSave(ParamsWriteContext ctx) {
		super.OnStoreSave(ctx);
		int storage = GEB_DRY_STORAGE_VERSION;
		ctx.Write(storage);
		for (int i = 0; i < GEB_DRY_SLOTS; i++) {
			float progress = m_GebDryProgress[i];
			ctx.Write(progress);
		}
	}

	override bool OnStoreLoad(ParamsReadContext ctx, int version) {
		if (!super.OnStoreLoad(ctx, version))
			return false;
		int storage;
		if (!ctx.Read(storage))
			return true;   // nothing saved after the base data: start from empty
		// A layout from a newer build than this one: keep the rack, drop the progress.
		if (storage < 1 || storage > GEB_DRY_STORAGE_VERSION)
			return true;
		for (int i = 0; i < GEB_DRY_SLOTS; i++) {
			float progress;
			if (!ctx.Read(progress))
				return false;
			m_GebDryProgress[i] = Math.Clamp(progress, 0, 1);
		}
		return true;
	}

	protected EntityAI GebFilletAt(int index) {
		if (!GetInventory())
			return null;
		return GetInventory().FindAttachment(InventorySlots.GetSlotIdFromString(GebSlotName(index)));
	}

	// Sets the slot's hang_<x>_* animations (Model.cfg fishdryingrack) for the
	// fillet on it, or back to rest for an empty slot.
	protected void GebPoseFillet(int index, EntityAI item) {
		float turn = 0;
		float yaw = 0;
		vector shift = vector.Zero;
		if (item)
			GebHangPose(item, turn, yaw, shift);
		string letters = "abcdef";
		string prefix = "hang_" + letters.Substring(index, 1) + "_";
		SetAnimationPhase(prefix + "x", 0.5 + shift[0] / 4.0);
		SetAnimationPhase(prefix + "y", 0.5 + shift[1] / 4.0);
		SetAnimationPhase(prefix + "z", 0.5 + shift[2] / 4.0);
		SetAnimationPhase(prefix + "turn", GebTurnPhase(turn));
		SetAnimationPhase(prefix + "yaw", GebTurnPhase(yaw));
	}

	// ------------------------------------------------------------ drying

	static GebDryingRackConf GebDryConf() {
		if (!m_gebsConfig || !m_gebsConfig.General)
			return null;
		return m_gebsConfig.General.DryingRackSettings;
	}

	// True while rain and snowfall are both at or below StallThreshold.
	static bool GebIsDryingWeather(GebDryingRackConf cfg) {
		Weather weather = g_Game.GetWeather();
		if (!cfg || !weather)
			return false;
		float wet = 0;
		if (weather.GetRain())
			wet = weather.GetRain().GetActual();
		if (weather.GetSnowfall())
			wet = Math.Max(wet, weather.GetSnowfall().GetActual());
		return wet <= cfg.StallThreshold;
	}

	// 1 in still air, 1 + WindScale at the map's strongest wind.
	static float GebWindFactor(GebDryingRackConf cfg) {
		Weather weather = g_Game.GetWeather();
		if (!cfg || !weather || weather.GetWindMaximumSpeed() <= 0)
			return 1.0;
		float wind = Math.Clamp(weather.GetWindSpeed() / weather.GetWindMaximumSpeed(), 0, 1);
		return 1.0 + Math.Max(cfg.WindScale, 0) * wind;
	}

	// Whether fillets on this rack are drying right now: drying is on, the rack
	// stands in the world, isn't ruined, and the weather is dry enough. Also
	// what pauses their decay (geb_ediblebase.c).
	bool GebIsDrying() {
		if (GetHierarchyParent() || IsRuined())
			return false;
		GebDryingRackConf cfg = GebDryConf();
		return cfg && cfg.Enable && GebIsDryingWeather(cfg);
	}

	protected void GebStartDrying() {
		if (!g_Game.IsServer())
			return;
		if (!GetInventory() || GetInventory().AttachmentCount() == 0)
			return;
		if (!m_GebDryTimer)
			m_GebDryTimer = new Timer(CALL_CATEGORY_GAMEPLAY);
		if (!m_GebDryTimer.IsRunning())
			m_GebDryTimer.Run(GEB_DRY_TICK, this, "GebDryTick", null, true);
	}

	// Server, every GEB_DRY_TICK seconds while the rack holds a fillet.
	void GebDryTick() {
		if (!GetInventory() || GetInventory().AttachmentCount() == 0) {
			m_GebDryTimer.Stop();
			return;
		}
		if (!GebIsDrying())
			return;
		GebDryingRackConf cfg = GebDryConf();
		float minutes = Math.Max(cfg.MinutesToDry, 0.1);
		float step = GEB_DRY_TICK * GebWindFactor(cfg) / (minutes * 60.0);
		for (int i = 0; i < GEB_DRY_SLOTS; i++) {
			Edible_Base fillet = Edible_Base.Cast(GebFilletAt(i));
			if (!fillet || !fillet.HasFoodStage() || fillet.GetFoodStageType() != FoodStageType.RAW || fillet.GetIsFrozen())
				continue;
			m_GebDryProgress[i] = m_GebDryProgress[i] + step;
			if (m_GebDryProgress[i] >= 1.0) {
				fillet.ChangeFoodStage(FoodStageType.DRIED);
				fillet.ResetCookingTime();
				m_GebDryProgress[i] = 0;
			}
		}
	}

	// ------------------------------------------------------------ staying put

	// A built rack stays where it was assembled: no "Pick up", no dragging it
	// into hands or any inventory. (It used to be carried and placed with
	// vanilla's hologram; the kit took over its placing.) To move it, take it
	// apart: "Dismantle drying rack" (GebActionDismantleDryingRack) gives back
	// its kit and its six long sticks, as vanilla's shelters give back theirs.
	override bool CanPutIntoHands(EntityAI parent) {
		return false;
	}

	override bool CanPutInCargo(EntityAI parent) {
		return false;
	}

	override void SetActions() {
		super.SetActions();
		AddAction(GebActionDismantleDryingRack);
	}

	// Server: the fillets drop round the rack, the kit lies where it stood,
	// turned its way, and the six long sticks fall beside it, all in the rack's
	// condition (and the sticks as wet as the rack); then the rack is gone.
	void GebDismantle(PlayerBase player) {
		if (!g_Game.IsServer() || GetHierarchyParent())
			return;
		// half the rack's footprint (its geometry is 1.44 x 0.88 m), flat
		MiscGameplayFunctions.DropAllItemsInInventoryInBounds(this, Vector(0.6, 0.15, 0.35));

		vector at = GetPosition();
		vector turn = GetOrientation();
		float condition = GetHealth01("", "");
		ItemBase kit = ItemBase.Cast(g_Game.CreateObjectEx("geb_FishDryingRackKit", at, ECE_PLACE_ON_SURFACE));
		if (kit) {
			kit.SetOrientation(Vector(turn[0], 0, 0));
			kit.SetHealth01("", "", condition);
		}

		float stickHealth = condition * MiscGameplayFunctions.GetTypeMaxGlobalHealth("LongWoodenStick");
		geb_FishDryingRackKit.GebDropSticks(player, at, geb_FishDryingRackKit.GEB_KIT_STICKS, stickHealth, GetWet());
		DeleteSafe();
	}
}

// The Fish Drying Rack Kit: four stakes cut from a long stick, bundled with a
// rope (CraftDryingRack; data/tools/fishdryingrackkit.p3d, built by
// tools/dryrack). Placed the way vanilla's Shelter Kit is: in the hands,
// "Place", and the hologram is the rack itself (config
// geb_FishDryingRackKitPlacing), so the player sees where and which way it
// will stand. Placed, the kit becomes the site (geb_FishDryingRackSite, below)
// and is gone.
class geb_FishDryingRackKit : ItemBase {

	// Long sticks the rack takes besides the kit's own.
	static const int GEB_KIT_STICKS = 6;
	// How far from the player the site may be staked out (m). Vanilla's
	// hologram goes at most twice the rack's radius out (GetProjectionEntityPosition):
	// about 2 m for a rack 1.44 x 0.88 m and 1.1 m tall. The rest covers the
	// player shifting before the server's check.
	static const float GEB_PLACEMENT_REACH = 3.5;

	// Set by the server once the kit is placed (synced): from then on no one
	// draws it, for the moment it stays in the hands before the deploy action
	// deletes it, so the site and the kit don't show together. Vanilla's Shelter
	// Kit hides its model's selections (HideAllSelections); this model has none
	// to hide, so the whole kit goes invisible instead.
	protected bool m_GebPlaced;

	void geb_FishDryingRackKit() {
		RegisterNetSyncVariableBool("m_GebPlaced");
	}

	override void OnVariablesSynchronized() {
		super.OnVariablesSynchronized();
		if (m_GebPlaced)
			SetInvisible(true);
	}

	// Server: `count` long sticks, one each, in this health and wetness: thrown
	// down beside the player from their head when there is one, as vanilla
	// drops a pile, else round `at`.
	static void GebDropSticks(PlayerBase player, vector at, int count, float health, float wet) {
		array<ItemBase> dropped;
		if (player) {
			vector head;
			MiscGameplayFunctions.GetHeadBonePos(player, head);
			dropped = MiscGameplayFunctions.CreateItemBasePilesDispersed("LongWoodenStick", head, at, UAItemsSpreadRadius.NARROW, count, health, player);
		} else {
			dropped = MiscGameplayFunctions.CreateItemBasePiles("LongWoodenStick", at, count, health, true);
		}
		if (!dropped)
			return;
		foreach (ItemBase stick : dropped) {
			if (stick)
				stick.SetWet(wet);
		}
	}

	// Vanilla's kit placing: the hologram is "<kit>Placing", the kit stays in
	// the hands through the placing animation, and the deploy action deletes
	// it when it ends (ActionDeployObject, KitBase).
	override bool IsBasebuildingKit() {
		return true;
	}

	override bool IsDeployable() {
		return true;
	}

	// The sticks go into the site now. The slot stays in the config only so
	// kits saved before 4.0.2 load with their sticks (GebReleaseSticks).
	override bool CanReceiveAttachment(EntityAI attachment, int slotId) {
		return false;
	}

	override bool CanDisplayAttachmentSlot(int slot_id) {
		return false;
	}

	override void AfterStoreLoad() {
		super.AfterStoreLoad();
		if (g_Game.IsServer())
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).Call(GebReleaseSticks);
	}

	// Server: a kit from before 4.0.2 that still holds sticks lets them go
	// where it lies, one long stick each, in their condition.
	protected void GebReleaseSticks() {
		if (!GetInventory())
			return;
		ItemBase sticks = ItemBase.Cast(GetInventory().FindAttachment(InventorySlots.GetSlotIdFromString("GebDryingRackSticks")));
		if (!sticks)
			return;
		int count = Math.Max(sticks.GetQuantity(), 1);
		float health = sticks.GetHealth("", "");
		float wet = sticks.GetWet();
		vector at = GetPosition();
		sticks.DeleteSafe();
		GebDropSticks(null, at, count, health, wet);
	}

	// Also the server's check: the server never runs the hologram's floating,
	// slope or reach tests, so without this a modified client could stake a
	// site out anywhere.
	override bool CanBePlaced(Man player, vector position) {
		if (!super.CanBePlaced(player, position))
			return false;
		if (!player)
			return true;
		return vector.DistanceSq(player.GetPosition(), position) <= GEB_PLACEMENT_REACH * GEB_PLACEMENT_REACH;
	}

	// Server: the site where the rack will stand, in the kit's condition, level
	// and turned as the hologram was. The kit itself goes when the deploy action
	// ends; till then it is hidden (m_GebPlaced).
	override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0") {
		super.OnPlacementComplete(player, position, orientation);
		if (!g_Game.IsServer())
			return;
		geb_FishDryingRackSite site = geb_FishDryingRackSite.Cast(g_Game.CreateObjectEx("geb_FishDryingRackSite", position, ECE_PLACE_ON_SURFACE));
		if (site) {
			site.SetPosition(position);
			site.SetOrientation(Vector(orientation[0], 0, 0));
			site.SetHealth01("", "", GetHealth01("", ""));
		}
		m_GebPlaced = true;
		SetSynchDirty();
		if (!g_Game.IsMultiplayer())
			SetInvisible(true);
	}

	override string GetPlaceSoundset() {
		return "Shelter_Site_Build_Start_SoundSet";
	}

	override string GetLoopDeploySoundset() {
		return "Shelter_Site_Build_Loop_SoundSet";
	}

	override string GetDeploySoundset() {
		return "Shelter_Site_Build_Finish_SoundSet";
	}

	override void SetActions() {
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionDeployObject);
	}
}

// The Fish Drying Rack Site: a placed kit, staked out where the rack will
// stand (data/tools/fishdryingracksite.p3d, built by tools/dryrack, in the
// rack's own frame): its stakes where the rack's legs go, twine round them,
// the rope coiled at one end. Long sticks don't stack in DayZ 1.30 (varStackMax
// 1) outside a slot that allows it, so the six go into the site's
// GebDryingRackSticks slot (stackMax 6, data/tools/config.cpp) one at a time,
// the way a shelter site takes its sticks, and each lies inside the stakes as
// it goes in (Model.cfg fishdryingracksite, stick_1-6). With all six in,
// "Assemble drying rack" (GebActionAssembleDryingRack) builds the rack in the
// site's place, turned its way. The site never goes into hands; "Pack up
// drying rack site" (GebActionPackUpDryingRackSite) gives the kit back and lets
// the sticks go.
class geb_FishDryingRackSite : ItemBase {

	int GebStickCount() {
		if (!GetInventory())
			return 0;
		ItemBase sticks = ItemBase.Cast(GetInventory().FindAttachment(InventorySlots.GetSlotIdFromString("GebDryingRackSticks")));
		if (!sticks)
			return 0;
		int count = sticks.GetQuantity();
		return count;
	}

	// Ready to assemble: standing in the world, not ruined, all six sticks in.
	bool GebCanAssemble() {
		return !GetHierarchyParent() && !IsRuined() && GebStickCount() >= geb_FishDryingRackKit.GEB_KIT_STICKS;
	}

	override void EEInit() {
		super.EEInit();
		GebShowSticks();
	}

	override void AfterStoreLoad() {
		super.AfterStoreLoad();
		GebShowSticks();
	}

	override void EEItemAttached(EntityAI item, string slot_name) {
		super.EEItemAttached(item, slot_name);
		GebShowSticks();
	}

	override void EEItemDetached(EntityAI item, string slot_name) {
		super.EEItemDetached(item, slot_name);
		GebShowSticks();
	}

	// Server: one stick lying in the site for each in its slot (the phases
	// reach every client). Also called when a stick joins the stack already
	// there (LongWoodenStick.OnQuantityChanged, below).
	void GebShowSticks() {
		if (!g_Game.IsServer())
			return;
		int count = GebStickCount();
		for (int i = 1; i <= geb_FishDryingRackKit.GEB_KIT_STICKS; i++) {
			float hidden = 1;
			if (i <= count)
				hidden = 0;
			SetAnimationPhase("stick_" + i.ToString(), hidden);
		}
	}

	override bool CanPutIntoHands(EntityAI parent) {
		return false;
	}

	override bool CanPutInCargo(EntityAI parent) {
		return false;
	}

	override void SetActions() {
		super.SetActions();
		AddAction(GebActionAssembleDryingRack);
		AddAction(GebActionPackUpDryingRackSite);
	}

	// Server: the rack takes the site's place, upright and turned its way, in
	// the condition of the worse of the site and its sticks (a rack dismantles
	// into parts in its own condition, so building it new would repair them);
	// the site and its sticks are used up.
	void GebAssemble() {
		if (!g_Game.IsServer() || !GebCanAssemble())
			return;
		vector at = GetPosition();
		vector turn = GetOrientation();
		float condition = GetHealth01("", "");
		float wet = 0;
		ItemBase sticks = ItemBase.Cast(GetInventory().FindAttachment(InventorySlots.GetSlotIdFromString("GebDryingRackSticks")));
		if (sticks) {
			condition = Math.Min(condition, sticks.GetHealth01("", ""));
			wet = sticks.GetWet();
		}
		ItemBase rack = ItemBase.Cast(g_Game.CreateObjectEx("geb_FishDryingRack", at, ECE_PLACE_ON_SURFACE));
		if (!rack)
			return;
		rack.SetPosition(at);
		rack.SetOrientation(Vector(turn[0], 0, 0));
		rack.SetHealth01("", "", condition);
		rack.SetWet(wet);
		DeleteSafe();
	}

	// Server: the kit comes back into the player's hands (the action asks for
	// empty ones; on the ground if they can't take it), in the site's
	// condition, and the sticks in the site fall beside it, one long stick each.
	void GebPackUp(PlayerBase player) {
		if (!g_Game.IsServer())
			return;
		vector at = GetPosition();
		float condition = GetHealth01("", "");
		ItemBase sticks = ItemBase.Cast(GetInventory().FindAttachment(InventorySlots.GetSlotIdFromString("GebDryingRackSticks")));
		int count = 0;
		float stickHealth = 0;
		float stickWet = 0;
		if (sticks) {
			count = Math.Max(sticks.GetQuantity(), 1);
			stickHealth = sticks.GetHealth("", "");
			stickWet = sticks.GetWet();
			sticks.DeleteSafe();
		}
		EntityAI kit;
		if (player && !player.GetHumanInventory().GetEntityInHands())
			kit = player.GetHumanInventory().CreateInHands("geb_FishDryingRackKit");
		if (!kit)
			kit = EntityAI.Cast(g_Game.CreateObjectEx("geb_FishDryingRackKit", at, ECE_PLACE_ON_SURFACE));
		if (kit)
			kit.SetHealth01("", "", condition);
		if (count > 0)
			geb_FishDryingRackKit.GebDropSticks(player, at, count, stickHealth, stickWet);
		DeleteSafe();
	}
}

// A long stick added to the stack already in a site's slot changes the
// stack's quantity rather than attaching anything: the site shows it too.
modded class LongWoodenStick {
	override void OnQuantityChanged(float delta) {
		super.OnQuantityChanged(delta);
		geb_FishDryingRackSite site = geb_FishDryingRackSite.Cast(GetHierarchyParent());
		if (site)
			site.GebShowSticks();
	}
}
