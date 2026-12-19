/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// At elevated debug logging each fishing cycle's bite window is logged.
modded class CAContinuousRepeatFishing {
	// While a reel-in fight runs (geb_reelfight.c) the cast's clock stops: no
	// new cycle, no new bite and no end to the current one, so the action stays
	// in vanilla's "fish biting" loop until the fight's result sets
	// m_FishingResult. Then it finishes the way vanilla's own catch does.
	override int Execute(ActionData action_data) {
		FishingActionData fad = FishingActionData.Cast(action_data);
		if (fad && fad.m_GebReel) {
			if (!action_data.m_Player)
				return UA_ERROR;
			if (fad.m_FishingResult != -1)
				return UA_FINISHED;
			return UA_PROCESSING;
		}
		return super.Execute(action_data);
	}

	override void SetNewSignalData(float startTime, float durationTime) {
		super.SetNewSignalData(startTime, durationTime);

		if (GebGetDebugLevel() == ELEVATED_DEBUG) {
			if (m_SignalStartTime == NO_SIGNAL || m_SignalDuration == NO_SIGNAL)
				GebsfishLogger.Debug("Cycle of " + m_TimeToComplete + " s has no bite signal (requested start " + startTime + " s, duration " + durationTime + " s).", "FishingCA");
			else
				GebsfishLogger.Debug("Bite signal at " + m_SignalStartTime + " s for " + m_SignalDuration + " s in a " + m_TimeToComplete + " s cycle (requested start " + startTime + " s, duration " + durationTime + " s).", "FishingCA");
		}
	}
}
