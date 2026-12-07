/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// YieldItemJunk and YieldItemJunkEmpty are defined in vanilla DayZ at
// 4_World/DayZ/Systems/AnimalCatchingSystem/YieldItems/YieldsFishingJunk.c,
// so the modded class declarations have to live in 4_World too. Trying to
// mod them from 3_Game fails with "Unknown type 'YieldItemJunk'" because
// 3_Game cannot see 4_World types.

modded class YieldItemJunk {
	protected int m_GebMinHealthLevel = 3;
	protected int m_GebMaxHealthLevel = 3;

	// Kept as configured; GebRollHealthLevel clamps them when it rolls.
	void GebSetHealthLevelRange(int minHealthLevel, int maxHealthLevel) {
		m_GebMinHealthLevel = minHealthLevel;
		m_GebMaxHealthLevel = maxHealthLevel;
	}

	// Junk skips the rod's signal cycle: vanilla gives it a flat chance every
	// cycle. Scale that chance by GeneralSettings.BiteRateMultiplier so a server
	// that slows bites slows junk with them; a flat chance's wait is 1 / chance,
	// so this scales the wait exactly as the cycle stretch does for fish, up to
	// a bite every cycle. 1.0 leaves vanilla's chance unchanged.
	override float GetChanceForYieldItem(CatchingContextBase ctx) {
		float chance = super.GetChanceForYieldItem(ctx) * GebGetBiteRate();
		return Math.Min(chance, 1.0);
	}

	// Vanilla calls SetHealthLevel(STATE_BADLY_DAMAGED) here. We override to
	// roll a configurable [min..max] health level so server admins can decide
	// how broken the junk catches are. Skip super so vanilla's hard-coded
	// BADLY_DAMAGED set doesn't fight ours.
	override void OnEntityYieldSpawned(EntityAI spawn) {
		if (!spawn)
			return;

		spawn.SetHealthLevel(GebRollHealthLevel(m_GebMinHealthLevel, m_GebMaxHealthLevel), "");
	}
}
