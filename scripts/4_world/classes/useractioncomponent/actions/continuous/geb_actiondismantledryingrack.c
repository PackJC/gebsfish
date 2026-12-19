/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// "Dismantle drying rack": empty-handed, at a built Fish Drying Rack
// (geb_fishdryingrack.c), untie the frame for vanilla's quick deconstruction time. The fillets on it
// drop to the ground, and its kit and six long sticks come back where it stood,
// so it can be carried off and placed again somewhere else; the rack itself
// never goes into hands (Cole, 2026-10-14). Same animation as assembling it:
// vanilla's empty-handed full-body work loop (ActionMineBushByHand's
// CMD_ACTIONFB_INTERACT).
class GebActionDismantleDryingRackCB : ActionContinuousBaseCB {
	override void CreateActionComponent() {
		m_ActionData.m_ActionComponent = new CAContinuousTime(UATimeSpent.BASEBUILDING_DECONSTRUCT_FAST);
	}
};

class GebActionDismantleDryingRack : ActionContinuousBase {
	void GebActionDismantleDryingRack() {
		m_CallbackClass = GebActionDismantleDryingRackCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_LOW;
		m_Text = "#STR_action_dismantledryingrack";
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

	// Empty hands, as vanilla's ActionMineBushByHand asks for this animation.
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item) {
		if (item || player.IsPlacingLocal() || player.IsPlacingServer())
			return false;
		geb_FishDryingRack rack = geb_FishDryingRack.Cast(target.GetObject());
		return rack && !rack.GetHierarchyParent();
	}

	override void OnFinishProgressServer(ActionData action_data) {
		geb_FishDryingRack rack = geb_FishDryingRack.Cast(action_data.m_Target.GetObject());
		if (!rack)
			return;
		rack.GebDismantle(action_data.m_Player);
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty(m_SpecialtyWeight);
	}
};
