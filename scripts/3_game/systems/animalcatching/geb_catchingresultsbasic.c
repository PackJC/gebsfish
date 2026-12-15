/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

modded class CatchingResultBasic {
	// Returns the species classname (e.g. "geb_BlueGill") of the yield this
	// result is bound to. Used by the catching context's debug logs to print
	// a readable identifier for the pre-determined catch -- vanilla's default
	// object-to-string on YieldItemBase produces an array-like dump that's
	// not useful in logs.
	string GebGetFishingResultName() {
		if (!m_YItem)
			return "<unresolved>";
		return m_YItem.GetType();
	}

	// The same classname, or "" when no yield is bound (the reel minigame
	// reads what is on the line from it).
	string GebGetYieldType() {
		if (!m_YItem)
			return "";
		return m_YItem.GetType();
	}

	// The yield itself, or null (the reel minigame asks it whether the catch
	// is junk: YieldItemJunk lives in 4_World).
	YieldItemBase GebGetYieldItem() {
		return m_YItem;
	}
}
