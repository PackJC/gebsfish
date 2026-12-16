/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

modded class PluginRecipesManager {
	override void RegisterRecipies() {
		super.RegisterRecipies();
		// Fixed membership/order on both peers, independent of fish.json.
		RegisterRecipe(new CraftBambooFishingNet);
		RegisterRecipe(new RepairFishingPole);
		RegisterRecipe(new RepairBambooFishingNet);
		RegisterRecipe(new CraftHookFromWire);
		RegisterRecipe(new CraftFishMount);
		RegisterRecipe(new CraftMediumFishMount);
		RegisterRecipe(new CraftLargeFishMount);
		RegisterRecipe(new CraftDryingRack);
		RegisterRecipe(new CraftFishingLocker);
		RegisterRecipe(new CraftFishTankStand);
		RegisterRecipe(new GebPrepareFishData);
	}
};
