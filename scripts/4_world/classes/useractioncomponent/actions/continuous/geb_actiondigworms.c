/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

modded class ActionDigWorms {
	string GetConfiguredDigWormSpawnType() {
		int debugLevel = GebGetDebugLevel();

		if (!m_gebsConfig || !m_gebsConfig.General || !m_gebsConfig.General.DigWormsSettings) {
			if (debugLevel >= 1)
				GebsfishLogger.Debug("Dig-worms: config missing -- using fallback", "DigWorms");
			return GetFallbackDigWormSpawnType();
		}
		ref array<ref GebBugEntry> catches = m_gebsConfig.General.DigWormsSettings.Catches;
		if (!catches || catches.Count() == 0) {
			if (debugLevel >= 1)
				GebsfishLogger.Debug("Dig-worms: Catches table empty -- using fallback", "DigWorms");
			return GetFallbackDigWormSpawnType();
		}

		TStringArray names = new TStringArray;
		TFloatArray weights = new TFloatArray;
		foreach (GebBugEntry wormEntry : catches) {
			if (!wormEntry || wormEntry.Classname == "" || wormEntry.CatchChance <= 0)
				continue;
			names.Insert(wormEntry.Classname);
			weights.Insert(wormEntry.CatchChance);
		}

		int pick = GebWeightedPick.Pick(names, weights, debugLevel, "DigWorms");
		if (pick < 0)
			return GetFallbackDigWormSpawnType();
		return names[pick];
	}

	// Fallback used when the config is missing, empty, or has zero total weight.
	// Always returns vanilla "Worm" so server owners who explicitly remove grubs
	// from their config never get them spawned anyway. Grubs only appear when
	// they're actively configured in DigWormsSettings.Catches.
	string GetFallbackDigWormSpawnType() {
		return "Worm";
	}

	// Returns the per-attempt find chance from the consolidated DigWormsSettings
	// section, clamped to [0, 1]. Defaults to 1.0 (always finds, matching
	// vanilla-style behavior) when the config is unavailable so missing
	// config never blocks the action.
	float GetDigWormsFindChance() {
		if (!m_gebsConfig || !m_gebsConfig.General || !m_gebsConfig.General.DigWormsSettings)
			return 1.0;

		return Math.Clamp(m_gebsConfig.General.DigWormsSettings.FindChance, 0.0, 1.0);
	}

	override void OnFinishProgressServer(ActionData action_data) {
		if (!action_data || !action_data.m_Player || !action_data.m_MainItem || !action_data.m_Target)
			return;

		int debugLevel = GebGetDebugLevel();

		int amount = action_data.m_MainItem.GetOnDigWormsAmount();
		float findChance = GetDigWormsFindChance();

		if (debugLevel >= 1) {
			GebsfishLogger.Debug("Dig-worms attempt start: amount=" + amount + " findChance=" + findChance, "DigWorms");
		}

		int hits = 0;
		int misses = 0;
		// Each of the N attempts rolls its own find chance. On a miss, that
		// slot produces nothing. So expected yield is roughly amount * findChance.
		for (int i = 0; i < amount; i++) {
			float perRoll;
			if (!GebRollChance(findChance, perRoll)) {
				misses++;
				if (debugLevel == ELEVATED_DEBUG)
					GebsfishLogger.Debug("Dig-worms slot " + i + ": miss (roll=" + perRoll + ")", "DigWorms");
				continue;
			}
			hits++;

			string spawnType = GetConfiguredDigWormSpawnType();
			if (debugLevel == ELEVATED_DEBUG)
				GebsfishLogger.Debug("Dig-worms slot " + i + ": hit (roll=" + perRoll + ") spawning " + spawnType, "DigWorms");
			g_Game.CreateObjectEx(spawnType, action_data.m_Target.GetCursorHitPos(), ECE_PLACE_ON_SURFACE);
		}

		if (debugLevel >= 1) {
			GebsfishLogger.Debug("Dig-worms attempt complete: hits=" + hits + " misses=" + misses + " (amount=" + amount + ")", "DigWorms");
		}

		MiscGameplayFunctions.DealEvinronmentAdjustedDmg(action_data.m_MainItem, action_data.m_Player, 4);
	}
}
