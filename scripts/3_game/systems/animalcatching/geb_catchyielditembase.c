/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

modded class YieldItemBase {

	// No modded constructor on purpose: modded ctors STACK on the vanilla
	// one (both bodies run), they don't replace it. The old copy of the
	// vanilla ctor here made every yield item set m_BaseWeight and run
	// Init() twice per construction.

	override void Init(){
		super.Init();
		GetGebSettingsConfig();
	}

	int GebGetCatchProbability() {
		return m_BaseWeight;
	}
}

// YieldItemJunk and YieldItemJunkEmpty live in vanilla's 4_World scope
// (4_World/DayZ/Systems/AnimalCatchingSystem/YieldItems/YieldsFishingJunk.c),
// so any modded class for them has to live in 4_World too. See
// scripts/4_world/systems/animalcatchingsystem/yielditems/geb_yieldjunk.c.
