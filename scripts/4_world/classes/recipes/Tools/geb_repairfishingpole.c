/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

class RepairFishingPole : RecipeBase {
	override void Init() {
		m_Name = "#repair";
		m_IsInstaRecipe = false;//should this recipe be performed instantly without animation
		m_AnimationLength = 2.5;//animation length in relative time units
		m_Specialty = -0.02;// value > 0 for roughness, value < 0 for precision


		//conditions
		m_MinDamageIngredient[0] = -1;//-1 = disable check
		m_MaxDamageIngredient[0] = 3;//-1 = disable check

		m_MinQuantityIngredient[0] = -1;//-1 = disable check
		m_MaxQuantityIngredient[0] = -1;//-1 = disable check

		m_MinDamageIngredient[1] = 1;//-1 = disable check
		m_MaxDamageIngredient[1] = 3;//-1 = disable check

		m_MinQuantityIngredient[1] = -1;//-1 = disable check
		m_MaxQuantityIngredient[1] = -1;//-1 = disable check
		//----------------------------------------------------------------------------------------------------------------------

		//INGREDIENTS
		//ingredient 1
		InsertIngredient(0,"geb_FishingRodRepairKit");//you can insert multiple ingredients this way

		m_IngredientAddHealth[0] = 0;// 0 = do nothing
		m_IngredientSetHealth[0] = -1; // -1 = do nothing
		m_IngredientAddQuantity[0] = -1;
		m_IngredientDestroy[0] = false;//true = destroy, false = do nothing
		m_IngredientUseSoftSkills[0] = true;// set 'true' to allow modification of the values by softskills on this ingredient

		//ingredient 2
		InsertIngredient(1,"FishingRod_Base",DayZPlayerConstants.CMD_ACTIONFB_CLEANING_WEAPON, true);

		m_IngredientAddHealth[1] = 0;// 0 = do nothing
		m_IngredientSetHealth[1] = -1; // -1 = do nothing
		m_IngredientAddQuantity[1] = 0;// 0 = do nothing
		m_IngredientDestroy[1] = false;// false = do nothing
		m_IngredientUseSoftSkills[1] = false;// set 'true' to allow modification of the values by softskills on this ingredient
	}

	override bool CanDo(ItemBase ingredients[], PlayerBase player) {
		if (m_gebsConfig && m_gebsConfig.General && m_gebsConfig.General.RecipeToggles && !m_gebsConfig.General.RecipeToggles.RepairFishingPole)
			return false;

		PluginRepairing moduleRepairing = PluginRepairing.Cast(GetPlugin(PluginRepairing));
		if (!moduleRepairing)
			return false;   // plugin missing -- repair unavailable, not a crash
		return moduleRepairing.CanRepair(ingredients[0], ingredients[1]);
	}

	override void Do(ItemBase ingredients[], PlayerBase player,array<ItemBase> results, float specialty_weight) {
		PluginRepairing moduleRepairing = PluginRepairing.Cast(GetPlugin(PluginRepairing));
		if (!moduleRepairing)
			return;
		moduleRepairing.Repair(player, ingredients[0], ingredients[1], m_Specialty);

		// Cap the result at Worn (HealthLevel 1) instead of letting
		// PluginRepairing bring it all the way to Pristine. Matches
		// RepairBambooFishingNet behavior so the player can't restore
		// a rod to factory condition with a single repair kit -- repairs
		// keep items usable but show wear.
		if (ingredients[1] && ingredients[1].GetHealthLevel() < 1)
			ingredients[1].SetHealthLevel(1, "");
	}

	override bool IsRepeatable() {
		return true;
	}
}
