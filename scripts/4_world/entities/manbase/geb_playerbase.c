/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// Seated actions come from the player, not the vehicle: the jon boat's
// "switch lights" interact prompt for the driver seat, and (for now) the
// trailer's unhitch from the car's seat.
modded class PlayerBase {
	// Server: the reel minigame's use button as this player's client last
	// reported it (geb_reelfight.c, INPUT_UDT_REEL), whether it has reported
	// it during the current fight, and when (g_Game.GetTime, ms).
	bool m_GebReelHold;
	bool m_GebReelHoldKnown;
	int m_GebReelHoldAt;

	override void SetActions(out TInputActionMap InputActionMap) {
		super.SetActions(InputActionMap);
		AddAction(GebActionSwitchBoatLightsSeat, InputActionMap);
		AddAction(GebActionUnhitchTrailerSeat, InputActionMap);    // TEMPORARY, with the trailer's auto-hitch
	}

	override bool OnInputUserDataProcess(int userDataType, ParamsReadContext ctx) {
		if (userDataType == GebReelFight.INPUT_UDT_REEL) {
			bool hold;
			if (!ctx.Read(hold))
				return false;
			m_GebReelHold = hold;
			m_GebReelHoldKnown = true;
			m_GebReelHoldAt = g_Game.GetTime();
			return true;
		}
		return super.OnInputUserDataProcess(userDataType, ctx);
	}

	// The reel-in minigame's result (geb_reelfight.c), applied on this
	// player's client and on the server at the same simulation step. The id
	// travels as one byte, so another mod could use the same one: the data
	// starts with SJ_REEL_MAGIC, and anything else goes on to the rest of the
	// chain. (A context can't be rewound, so that juncture reaches the others
	// without its first four bytes; with an id no other known mod uses, this
	// only matters if one picks 173 too.)
	override void OnSyncJuncture(int pJunctureID, ParamsReadContext pCtx) {
		if (pJunctureID == GebReelFight.SJ_REEL_RESULT) {
			int magic;
			if (pCtx.Read(magic) && magic == GebReelFight.SJ_REEL_MAGIC) {
				GebReelFight.OnResultJuncture(this, pCtx);
				return;
			}
		}
		super.OnSyncJuncture(pJunctureID, pCtx);
	}
}
