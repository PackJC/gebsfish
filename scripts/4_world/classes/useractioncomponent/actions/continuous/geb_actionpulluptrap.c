/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// "Pull up trap": empty-handed, at the buoy over a Fish Net Trap set on the
// bottom (geb_trapbuoy.c), haul the line in. The trap comes up into the hands
// and its catch into the inventory, as taking a trap and what it caught off
// the ground would, and the buoy is gone (geb_TrapBuoy.GebHaul). The deeper
// the trap, the longer the haul. Same animation as the drying rack's: vanilla's
// empty-handed full-body work loop (ActionMineBushByHand's
// CMD_ACTIONFB_INTERACT).
class GebActionPullUpTrapCB : ActionContinuousBaseCB {
	override void CreateActionComponent() {
		float seconds = GebActionPullUpTrap.GEB_BASE_SECONDS;
		geb_TrapBuoy buoy = geb_TrapBuoy.Cast(m_ActionData.m_Target.GetObject());
		if (buoy)
			seconds += buoy.GebDepth() * GebActionPullUpTrap.GEB_SECONDS_PER_METRE;
		m_ActionData.m_ActionComponent = new CAContinuousTime(Math.Min(seconds, GebActionPullUpTrap.GEB_MAX_SECONDS));
	}
};

class GebActionPullUpTrap : ActionContinuousBase {
	// 4 s plus a quarter of a second for each metre of line: about 5 s from
	// 5 m, 9 s from 20 m, never more than 15 s.
	static const float GEB_BASE_SECONDS = 4.0;
	static const float GEB_SECONDS_PER_METRE = 0.25;
	static const float GEB_MAX_SECONDS = 15.0;

	void GebActionPullUpTrap() {
		m_CallbackClass = GebActionPullUpTrapCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_LOW;
		m_Text = "#STR_action_pulluptrap";
	}

	// A little further than arm's length: the buoy floats beside the boat or
	// below the pier.
	override void CreateConditionComponents() {
		m_ConditionItem = new CCINone;
		m_ConditionTarget = new CCTCursor(UAMaxDistances.REPAIR);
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

	// Empty hands: the trap comes up into them, and vanilla's
	// ActionMineBushByHand asks for them for this animation.
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item) {
		if (item || player.IsPlacingLocal() || player.IsPlacingServer())
			return false;
		return geb_TrapBuoy.Cast(target.GetObject()) != null;
	}

	override void OnFinishProgressServer(ActionData action_data) {
		geb_TrapBuoy buoy = geb_TrapBuoy.Cast(action_data.m_Target.GetObject());
		if (!buoy)
			return;
		buoy.GebHaul(action_data.m_Player);
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty(m_SpecialtyWeight);
	}
};
