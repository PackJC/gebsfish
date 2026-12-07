/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// Fish Net Traps set on the bottom in deep water (Cole, 2026-10-28). Standing
// on a boat or a pier, a player places vanilla's Fish Net Trap on water at
// least DeepTrapSettings.MinWaterDepth deep (general.json, 5 m) with the usual
// Place action: the hologram sits on the water where they aim (the Hologram
// changes below), the trap goes to the bottom under that spot and is set there
// as vanilla sets one in the shallows, and a buoy floats on the surface over it
// (geb_TrapBuoy). The trap fishes as vanilla's does, from the bottom. "Pull up
// trap" at the buoy (GebActionPullUpTrap) brings it up into the player's hands
// with whatever it caught, as picking up a trap and its catch would. In
// shallower water the trap places as it always has.

// Where a trap goes to the bottom, worked out alike on the client (the
// hologram) and the server (the placing checks and the set itself).
class GebDeepTrap {
	// How far the spot on the water may be from the player's feet, in a
	// straight line: a little inside what "Pull up trap" reaches at the buoy
	// (vanilla targets nothing more than 3 m from the feet), so a trap set from
	// a pier can be pulled up from that pier. From a boat that is nearly 3 m
	// out; from a deck 2.5 m over the water, a little over a metre. A trap goes
	// over the side, not across the water.
	static const float REACH = 2.8;
	// The water may lie at most this far above the feet (a boat's floor).
	static const float REACH_UP = 1.0;
	// How close another trap on the bottom (its buoy, or the trap) may be. A
	// haul brings up what lies within 2 m of its trap (GEB_CATCH_RADIUS) and a
	// buoy finds its trap within 1 m, so traps this far apart never take each
	// other's catch or each other.
	static const float SPACING = 4.5;
	// A spot counts as on the water while it is this close to the surface.
	static const float SURFACE_TOLERANCE = 0.5;
	// Used until the client has the server's config.
	static const float DEFAULT_MIN_DEPTH = 5.0;

	static GebDeepTrapConf Settings() {
		if (!m_gebsConfig || !m_gebsConfig.General)
			return null;
		return m_gebsConfig.General.DeepTrapSettings;
	}

	static bool Enabled() {
		GebDeepTrapConf settings = Settings();
		return !settings || settings.Enable;
	}

	static float MinDepth() {
		GebDeepTrapConf settings = Settings();
		if (!settings)
			return GebDeepTrap.DEFAULT_MIN_DEPTH;
		return Math.Clamp(settings.MinWaterDepth, 1.0, 30.0);
	}

	// The bottom under a spot: the terrain, which runs on under the sea and
	// the ponds.
	static vector Bottom(vector spot) {
		return Vector(spot[0], g_Game.SurfaceY(spot[0], spot[2]), spot[2]);
	}

	// Metres of water over the bottom at a spot (GetWaterDepth measures how far
	// a point lies under the surface); 0 or less on land.
	static float Depth(vector spot) {
		return g_Game.GetWaterDepth(GebDeepTrap.Bottom(spot));
	}

	// The water's surface over a spot: the sea's mean level, as vanilla's water
	// checks take it (Surface.AllowedWaterSurface), or a pond's own.
	static vector Surface(vector spot) {
		if (g_Game.SurfaceIsSea(spot[0], spot[2]))
			return Vector(spot[0], g_Game.SurfaceGetSeaLevel(), spot[2]);
		vector bottom = GebDeepTrap.Bottom(spot);
		float depth = g_Game.GetWaterDepth(bottom);
		return Vector(spot[0], bottom[1] + depth, spot[2]);
	}

	// True when a trap placed at `spot` goes to the bottom: sea or pond water at
	// least MinDepth deep, the spot on its surface with nothing over it (a boat,
	// a pier, a player) and no other trap on the bottom near it, and in reach
	// of `player` when one is given. `ignore` and `ignoreToo` (the hologram, the
	// trap) are left out of the look upward and the look for other traps.
	static bool IsDeepSpot(vector spot, Man player = null, Object ignore = null, Object ignoreToo = null) {
		if (!GebDeepTrap.Enabled())
			return false;
		if (!g_Game.SurfaceIsSea(spot[0], spot[2]) && !g_Game.SurfaceIsPond(spot[0], spot[2]))
			return false;
		if (GebDeepTrap.Depth(spot) < GebDeepTrap.MinDepth())
			return false;
		vector surface = GebDeepTrap.Surface(spot);
		if (Math.AbsFloat(spot[1] - surface[1]) > GebDeepTrap.SURFACE_TOLERANCE)
			return false;
		if (player && !GebDeepTrap.InReach(player, surface))
			return false;
		if (!GebDeepTrap.HasRoom(spot, ignore, ignoreToo))
			return false;
		return GebDeepTrap.IsOpen(surface, ignore, ignoreToo);
	}

	static bool InReach(Man player, vector surface) {
		vector feet = player.GetPosition();
		if (surface[1] - feet[1] > GebDeepTrap.REACH_UP)
			return false;
		return vector.Distance(feet, surface) <= GebDeepTrap.REACH;
	}

	// No other trap on the bottom within SPACING of the spot: no buoy on the
	// surface there, and no trap lying on the bottom (one whose buoy is still
	// to come back after a restart).
	static bool HasRoom(vector spot, Object ignore = null, Object ignoreToo = null) {
		array<Object> atSurface = new array<Object>();
		g_Game.GetObjectsAtPosition3D(GebDeepTrap.Surface(spot), GebDeepTrap.SPACING, atSurface, null);
		foreach (Object floating : atSurface) {
			if (floating && floating.IsInherited(geb_TrapBuoy))
				return false;
		}
		array<Object> atBottom = new array<Object>();
		g_Game.GetObjectsAtPosition3D(GebDeepTrap.Bottom(spot), GebDeepTrap.SPACING, atBottom, null);
		foreach (Object sunk : atBottom) {
			if (!sunk || sunk == ignore || sunk == ignoreToo)
				continue;
			if (GebDeepTrap.OnBottom(Trap_FishNet.Cast(sunk)))
				return false;
		}
		return true;
	}

	// A trap lying loose under at least a metre of water: one set on the
	// bottom (vanilla never sets one under water).
	static bool OnBottom(EntityAI trap) {
		if (!trap || trap.GetHierarchyParent())
			return false;
		return g_Game.GetWaterDepth(trap.GetPosition()) >= 1.0;
	}

	// Nothing stands over the spot: a ray from 2.5 m above down to just over
	// the water meets nothing but the trap being placed (or its hologram). A
	// spot under a boat, a pier, a player or another trap's buoy is not one to
	// drop a trap on.
	static bool IsOpen(vector surface, Object ignore = null, Object ignoreToo = null) {
		RaycastRVParams ray = new RaycastRVParams(surface + Vector(0, 2.5, 0), surface + Vector(0, 0.05, 0), ignore);
		ray.with = ignoreToo;
		ray.type = ObjIntersectFire;
		ray.flags = CollisionFlags.ALLOBJECTS;
		array<ref RaycastRVResult> hits = new array<ref RaycastRVResult>();
		if (!DayZPhysics.RaycastRVProxy(ray, hits))
			return true;
		foreach (RaycastRVResult hit : hits) {
			if (!GebDeepTrap.Passable(hit, null))
				return false;
		}
		return true;
	}

	// A ray's hit that isn't something in the way: a Fish Net Trap (the one
	// being placed, or its hologram), and with `player` given, that player and
	// what they carry. The ground and everything else is in the way.
	static bool Passable(RaycastRVResult hit, Man player) {
		Object what = hit.obj;
		if (hit.parent)
			what = hit.parent;
		if (!what)
			return false;
		if (what.IsInherited(Trap_FishNet))
			return true;
		if (!player)
			return false;
		if (what == player)
			return true;
		EntityAI entity = EntityAI.Cast(what);
		return entity && entity.GetHierarchyRootPlayer() == player;
	}
}

modded class Trap_FishNet {
	// A deep-water spot is a place for the trap (it goes to the bottom under
	// it); everywhere else vanilla decides.
	override bool IsPlaceableAtPosition(vector position) {
		if (GebDeepTrap.IsDeepSpot(position, null, this))
			return true;
		return super.IsPlaceableAtPosition(position);
	}

	// Server: placed on deep water, the trap is set on the bottom under the
	// spot, level and turned as it was placed, by vanilla's own placing (it
	// moves the trap there, then sets and starts it), and the buoy goes on the
	// surface over it.
	override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0") {
		if (!g_Game.IsServer() || !GebDeepTrap.IsDeepSpot(position, null, this)) {
			super.OnPlacementComplete(player, position, orientation);
			return;
		}
		vector surface = GebDeepTrap.Surface(position);
		vector bottom = GebDeepTrap.Bottom(position);
		super.OnPlacementComplete(player, bottom, Vector(orientation[0], 0, 0));
		geb_TrapBuoy.GebSpawn(surface, bottom, orientation[0]);
	}

	// The bait goes in before the trap goes over the side: carried by a player,
	// a trap takes worms as well. Vanilla baits only a trap already set on the
	// ground, and one on the bottom is out of reach.
	override bool CanReceiveAttachment(EntityAI attachment, int slotId) {
		if (super.CanReceiveAttachment(attachment, slotId))
			return true;
		return attachment.IsInherited(Worm) && GetHierarchyRootPlayer() != null;
	}

	override bool CanDisplayAttachmentSlot(int slot_id) {
		if (super.CanDisplayAttachmentSlot(slot_id))
			return true;
		return GetHierarchyRootPlayer() != null;
	}

	// Server: a trap that comes back from the save lying on the bottom gets
	// its buoy back if the buoy didn't come back with it (a server whose
	// types.xml was merged before the buoy existed doesn't save buoys), so it
	// can always be pulled up. It looks once everything saved is back, a
	// minute in, before the buoys look for their traps.
	override void AfterStoreLoad() {
		super.AfterStoreLoad();
		if (g_Game.IsServer())
			g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(GebKeepBuoy, geb_TrapBuoy.GEB_CHECK_MS / 2, false);
	}

	override void EEDelete(EntityAI parent) {
		if (g_Game)
			g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(GebKeepBuoy);
		super.EEDelete(parent);
	}

	protected void GebKeepBuoy() {
		if (!GebDeepTrap.Enabled() || !GebDeepTrap.OnBottom(this) || geb_TrapBuoy.GebOver(this))
			return;
		geb_TrapBuoy.GebSpawn(GebDeepTrap.Surface(GetPosition()), GetPosition(), GetOrientation()[0]);
	}
}

// The buoy over a trap on the bottom (config data/tools/config.cpp; model,
// maps and Model.cfg built by tools/buoy). It floats where the trap was
// placed, bobbing on its own (Model.cfg trapbuoy, "time" sources), can't be
// picked up, carried or damaged, and remembers where its trap lies. A buoy
// whose trap is gone goes too.
class geb_TrapBuoy : Inventory_Base {
	// How often the server looks for the buoy's trap.
	static const int GEB_CHECK_MS = 120000;
	// How far from where it was set the buoy finds its trap, and how far round
	// the trap the loose things on the bottom come up with it.
	static const float GEB_TRAP_RADIUS = 1.0;
	static const float GEB_CATCH_RADIUS = 2.0;
	// Saved in front of the buoy's data. Raise it when the layout changes, and
	// keep reading the layouts before it.
	static const int GEB_STORAGE_VERSION = 1;

	// Server: where the trap lies on the bottom.
	protected vector m_GebTrapPos;
	// Metres of line down to it (synced: the haul takes longer the deeper).
	protected float m_GebDepth;

	void geb_TrapBuoy() {
		RegisterNetSyncVariableFloat("m_GebDepth", 0, 200, 1);
	}

	// Server: a buoy on the surface over a trap just set on the bottom.
	static geb_TrapBuoy GebSpawn(vector surface, vector bottom, float yaw) {
		geb_TrapBuoy buoy = geb_TrapBuoy.Cast(g_Game.CreateObjectEx("geb_TrapBuoy", surface, ECE_CREATEPHYSICS));
		if (!buoy)
			return null;
		buoy.SetOrientation(Vector(yaw, 0, 0));
		buoy.GebSetTrap(bottom, surface[1] - bottom[1]);
		return buoy;
	}

	void GebSetTrap(vector bottom, float depth) {
		m_GebTrapPos = bottom;
		m_GebDepth = depth;
		SetSynchDirty();
	}

	float GebDepth() {
		return m_GebDepth;
	}

	// Server: the buoy over a trap on the bottom, if it has one.
	static geb_TrapBuoy GebOver(EntityAI trap) {
		array<Object> near = new array<Object>();
		g_Game.GetObjectsAtPosition3D(GebDeepTrap.Surface(trap.GetPosition()), GEB_TRAP_RADIUS + 0.5, near, null);
		foreach (Object obj : near) {
			geb_TrapBuoy buoy = geb_TrapBuoy.Cast(obj);
			if (buoy && buoy.GebFindTrap() == trap)
				return buoy;
		}
		return null;
	}

	override void EEInit() {
		super.EEInit();
		if (!g_Game.IsServer())
			return;
		// A shot buoy would block the haul and lose the trap.
		SetAllowDamage(false);
		g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(GebCheckTrap, GEB_CHECK_MS, true);
	}

	override void EEDelete(EntityAI parent) {
		if (g_Game)
			g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(GebCheckTrap);
		super.EEDelete(parent);
	}

	override void OnStoreSave(ParamsWriteContext ctx) {
		super.OnStoreSave(ctx);
		int storage = GEB_STORAGE_VERSION;
		ctx.Write(storage);
		ctx.Write(m_GebTrapPos);
		ctx.Write(m_GebDepth);
	}

	override bool OnStoreLoad(ParamsReadContext ctx, int version) {
		if (!super.OnStoreLoad(ctx, version))
			return false;
		int storage;
		if (!ctx.Read(storage))
			return true;   // nothing saved after the base data: the check removes it
		if (storage < 1 || storage > GEB_STORAGE_VERSION)
			return true;
		vector trapPos;
		float depth;
		if (!ctx.Read(trapPos))
			return false;
		if (!ctx.Read(depth))
			return false;
		m_GebTrapPos = trapPos;
		m_GebDepth = depth;
		return true;
	}

	override void AfterStoreLoad() {
		super.AfterStoreLoad();
		SetSynchDirty();
	}

	override bool IsTakeable() {
		return false;
	}

	override bool CanPutIntoHands(EntityAI parent) {
		return false;
	}

	override bool CanPutInCargo(EntityAI parent) {
		return false;
	}

	override void SetActions() {
		super.SetActions();
		AddAction(GebActionPullUpTrap);
	}

	// Server: the trap on the bottom under the buoy, the one nearest where it
	// was set.
	Trap_FishNet GebFindTrap() {
		array<Object> near = new array<Object>();
		g_Game.GetObjectsAtPosition3D(m_GebTrapPos, GEB_TRAP_RADIUS, near, null);
		Trap_FishNet found;
		float best = GEB_TRAP_RADIUS * GEB_TRAP_RADIUS + 1;
		foreach (Object obj : near) {
			Trap_FishNet trap = Trap_FishNet.Cast(obj);
			if (!trap || trap.GetHierarchyParent())
				continue;
			float distance = vector.DistanceSq(trap.GetPosition(), m_GebTrapPos);
			if (distance < best) {
				best = distance;
				found = trap;
			}
		}
		return found;
	}

	// Server: a buoy whose trap is gone (an admin took it) goes too. The first
	// look comes two minutes after the server starts, when everything saved is
	// back. While the trap is there, it and its catch last as long as the buoy:
	// vanilla gives a trap eight hours on the ground, and no one comes by one
	// on the bottom to keep it.
	protected void GebCheckTrap() {
		Trap_FishNet trap = GebFindTrap();
		if (!trap) {
			DeleteSafe();
			return;
		}
		GebKeep(trap);
		array<ItemBase> loose = GebCatch(trap);
		foreach (ItemBase caught : loose)
			GebKeep(caught);
	}

	protected void GebKeep(EntityAI item) {
		float lifetime = GetLifetime();
		if (item.GetLifetime() < lifetime)
			item.SetLifetime(lifetime);
	}

	// Server: what lies loose round a trap on the bottom: its catch, or bait it
	// let go when it was done.
	protected array<ItemBase> GebCatch(Trap_FishNet trap) {
		array<ItemBase> loose = new array<ItemBase>();
		array<Object> near = new array<Object>();
		g_Game.GetObjectsAtPosition3D(trap.GetPosition(), GEB_CATCH_RADIUS, near, null);
		foreach (Object obj : near) {
			ItemBase item = ItemBase.Cast(obj);
			if (!item || item.GetHierarchyParent() || item.IsInherited(Trap_FishNet) || item.IsInherited(geb_TrapBuoy))
				continue;
			loose.Insert(item);
		}
		return loose;
	}

	// Server, "Pull up trap": the trap comes up into the player's hands (the
	// action asks for empty ones), stopped if it was still fishing, with any
	// bait still on it. What lies loose round it on the bottom (its catch, or
	// bait it let go when it was done) goes into the player's inventory, or by
	// their feet where it doesn't fit. Then the buoy is gone. A line whose trap
	// is gone comes up empty.
	void GebHaul(PlayerBase player) {
		if (!g_Game.IsServer() || !player)
			return;
		Trap_FishNet trap = GebFindTrap();
		if (!trap) {
			player.MessageImportant("#STR_action_trapbuoyempty");
			DeleteSafe();
			return;
		}

		array<ItemBase> loose = GebCatch(trap);
		if (trap.IsActive())
			trap.SetInactive();
		// Back to a trap's own lifetime once it is off the bottom.
		trap.SetLifetime(trap.GetLifetimeMax());
		GebBringUp(player, trap, true);
		foreach (ItemBase caught : loose)
			GebBringUp(player, caught, false);
		DeleteSafe();
	}

	// Into the hands if asked and they are free, else into the inventory, else
	// on the ground by the player, where vanilla drops things.
	protected void GebBringUp(PlayerBase player, EntityAI item, bool toHands) {
		if (toHands && !player.GetHumanInventory().GetEntityInHands() && player.GetHumanInventory().CanAddEntityInHands(item)) {
			player.ServerTakeEntityToHands(item);
			return;
		}
		if (player.ServerTakeEntityToInventory(FindInventoryLocationType.ATTACHMENT | FindInventoryLocationType.CARGO, item))
			return;
		InventoryLocation src = new InventoryLocation();
		InventoryLocation dst = new InventoryLocation();
		if (item.GetInventory().GetCurrentInventoryLocation(src) && GameInventory.SetGroundPosByOwner(player, item, dst))
			player.ServerTakeToDst(src, dst);
	}
}

// Placing a Fish Net Trap on deep water. Vanilla's placement looks for ground
// under the aim, and over deep water there is none in reach, so for a trap the
// hologram goes where the aim meets the water instead (client), and the tests
// written for ground, which a spot on the water fails by its nature, are
// skipped there. The server runs the same tests from the same spot before the
// trap is placed. Everywhere else vanilla's placement is unchanged.
modded class Hologram {
	// The spot being tested is a deep-water set (set at the start of each
	// EvaluateCollision).
	protected bool m_GebDeepTrap;

	override void UpdateHologram(float timeslice) {
		// Vanilla ends the placing when the item is gone or the player can't
		// place (jumping, swimming, raised, climbing...), and ending it deletes
		// this hologram. So nothing of it is read after super until the player
		// is known to still have it; only what was copied out before is safe.
		PlayerBase player = m_Player;
		bool trap = m_Parent != null && m_Parent.IsInherited(Trap_FishNet);
		super.UpdateHologram(timeslice);
		if (!trap || !player || player.GetHologramLocal() != this)
			return;
		// Vanilla holds the hologram still while the trap is being placed.
		if (!m_Projection || !GetUpdatePosition())
			return;
		vector spot;
		if (!GebDeepTrapAim(spot))
			return;
		SetProjectionPosition(spot);
		// Level on the water, turned as vanilla turns it (camera heading plus
		// the player's own rotation).
		vector turn = GetDefaultOrientation() + GetProjectionRotation();
		SetProjectionOrientation(Vector(turn[0], 0, 0));
		SetIsFloating(false);
		EvaluateCollision();
		RefreshTrigger();
		RefreshVisual();
	}

	// Where the aim meets the water, when that is a deep-water spot in reach:
	// the first point along the line of sight (in 15 cm steps) that lies under
	// the water, lifted onto the surface, and only if nothing stands between
	// the eye and it (the player and the trap in their hands don't count).
	protected bool GebDeepTrapAim(out vector spot) {
		vector from = g_Game.GetCurrentCameraPosition();
		vector dir = g_Game.GetCurrentCameraDirection();
		float range = vector.Distance(from, m_Player.GetPosition()) + GebDeepTrap.REACH;
		vector point;
		for (float along = 0.15; along <= range; along += 0.15) {
			point = from + dir * along;
			if (g_Game.GetWaterDepth(point) < 0)
				continue;
			spot = GebDeepTrap.Surface(point);
			RaycastRVParams ray = new RaycastRVParams(from, spot + Vector(0, 0.05, 0), m_Projection);
			ray.with = m_Player;
			ray.type = ObjIntersectFire;
			ray.flags = CollisionFlags.ALLOBJECTS;
			array<ref RaycastRVResult> hits = new array<ref RaycastRVResult>();
			if (DayZPhysics.RaycastRVProxy(ray, hits)) {
				foreach (RaycastRVResult hit : hits) {
					if (!GebDeepTrap.Passable(hit, m_Player))
						return false;
				}
			}
			return GebDeepTrap.IsDeepSpot(spot, m_Player, m_Projection);
		}
		return false;
	}

	override void EvaluateCollision(ItemBase action_item = null) {
		m_GebDeepTrap = false;
		if (m_Parent && m_Parent.IsInherited(Trap_FishNet) && m_Projection)
			m_GebDeepTrap = GebDeepTrap.IsDeepSpot(m_Projection.GetPosition(), m_Player, m_Projection, action_item);
		super.EvaluateCollision(action_item);
	}

	// Of course it is: that's the point.
	override bool IsUnderwater() {
		if (m_GebDeepTrap)
			return false;
		return super.IsUnderwater();
	}

	// No ground under a spot on the water to stand it on.
	override bool IsBaseViable() {
		if (m_GebDeepTrap)
			return true;
		return super.IsBaseViable();
	}

	// The water may lie well below a pier's deck; the spot's reach is checked
	// with it (GebDeepTrap.InReach) instead.
	override bool HeightPlacementCheck() {
		if (m_GebDeepTrap)
			return true;
		return super.HeightPlacementCheck();
	}
}
