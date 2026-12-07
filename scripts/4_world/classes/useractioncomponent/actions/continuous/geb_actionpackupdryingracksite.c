/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// "Pack up drying rack site": empty-handed, at a Fish Drying Rack Site
// (geb_fishdryingrack.c), pull up its stakes and coil its twine: the kit comes
// back into the hands and any long sticks in the site fall beside it, so a
// site put in the wrong place can be placed again. Vanilla's decrafting time,
// and the drying rack's empty-handed full-body work loop (ActionMineBushByHand's
// CMD_ACTIONFB_INTERACT).
class GebActionPackUpDryingRackSiteCB : ActionContinuousBaseCB {
	override void CreateActionComponent() {
		m_ActionData.m_ActionComponent = new CAContinuousTime(UATimeSpent.DEFAULT_DECRAFT);
	}
};

class GebActionPackUpDryingRackSite : ActionContinuousBase {
	void GebActionPackUpDryingRackSite() {
		m_CallbackClass = GebActionPackUpDryingRackSiteCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_LOW;
		m_Text = "#STR_action_packupdryingracksite";
	}

	override void CreateConditionComponents() {
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.DEFAULT);
	}

	override typename GetInputType() {
		return ContinuousInteractActionInput;
	}

	override bool HasTarget() {
		return true;
	}

	override bool UseMainItem() {
		return false;
	}

	override bool HasProgress() {
		return true;
	}

	override bool CanBeUsedLeaning() {
		return false;
	}

	// Empty hands: the kit comes back into them.
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item) {
		if (item || player.IsPlacingLocal() || player.IsPlacingServer())
			return false;
		geb_FishDryingRackSite site = geb_FishDryingRackSite.Cast(target.GetObject());
		return site && !site.GetHierarchyParent();
	}

	override void OnFinishProgressServer(ActionData action_data) {
		geb_FishDryingRackSite site = geb_FishDryingRackSite.Cast(action_data.m_Target.GetObject());
		if (!site)
			return;
		site.GebPackUp(action_data.m_Player);
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty(m_SpecialtyWeight);
	}
};
