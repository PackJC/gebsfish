/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// The reel-in minigame's adrenaline rush, on the fishing player's own screen
// (general.json ReelMinigameAdrenalineEnable). GebReelHud
// (scripts/4_world/systems/reelfight/geb_reelhud.c) drives it every frame:
// while the line tension is in the red the edges of the view close in dark
// red, throbbing with a racing heartbeat, with a little colour fringing; a
// snapped line jolts the view red and blurs it for a moment. Built only from
// post-process parameters vanilla's own hit, shock and tunnel-vision effects
// use, on layers of its own beside theirs. At rest the requester is stopped
// and vanilla's values come back.
class PPERequester_GebReelAdrenaline extends PPERequester_GameplayBase {
    // our own priority layers (vanilla's on these parameters are 100-800)
    protected static const int L_VIGNETTE = 270;
    protected static const int L_OVERLAY = 150;
    protected static const int L_FRINGE = 170;
    protected static const int L_CONTRAST = 270;
    protected static const int L_BLUR = 330;

    // rush 0..1: how strong the adrenaline is now; beat 0..1: the heartbeat's
    // pulse this frame; hit 0..1: what is left of a snap's jolt
    void SetRush(float rush, float beat, float hit) {
        float r = Math.Clamp(rush, 0, 1);
        float b = Math.Clamp(beat, 0, 1);
        float h = Math.Clamp(hit, 0, 1);

        // dark red closing in at the edges, throbbing with the heart
        float vignette = r * (0.3 + 0.35 * b) + 0.55 * h;
        SetTargetValueFloat(PostProcessEffectType.Glow, PPEGlow.PARAM_VIGNETTE, false, vignette, L_VIGNETTE, PPOperators.ADD);
        float red = Math.Clamp(0.22 * r + 0.12 * r * b + 0.3 * h, 0, 0.6);
        SetTargetValueColor(PostProcessEffectType.Glow, PPEGlow.PARAM_VIGNETTECOLOR, {red, 0.0, 0.0, 0.0}, L_VIGNETTE, PPOperators.ADD);

        // the picture a touch harder, as if every sense were sharper
        float contrast = 1 + 0.06 * r + 0.08 * h;
        SetTargetValueFloat(PostProcessEffectType.Glow, PPEGlow.PARAM_CONTRAST, false, contrast, L_CONTRAST, PPOperators.HIGHEST);

        // colour fringes at the screen's edges, kicking with each beat
        float fringe = 0.0025 * r * (0.4 + 0.6 * b) + 0.012 * h;
        SetTargetValueFloat(PostProcessEffectType.ChromAber, PPEChromAber.PARAM_POWERX, false, fringe, L_FRINGE, PPOperators.HIGHEST);
        SetTargetValueFloat(PostProcessEffectType.ChromAber, PPEChromAber.PARAM_POWERY, false, fringe, L_FRINGE, PPOperators.HIGHEST);

        // the snap: a red flash over the whole view, as vanilla's own hit
        // reaction, and a moment's blur
        SetTargetValueFloat(PostProcessEffectType.Glow, PPEGlow.PARAM_OVERLAYFACTOR, true, 0.06 * h, L_OVERLAY, PPOperators.HIGHEST);
        SetTargetValueColor(PostProcessEffectType.Glow, PPEGlow.PARAM_OVERLAYCOLOR, {5.0, 0.15, 0.15, 1.0}, L_OVERLAY, PPOperators.HIGHEST);
        SetTargetValueFloat(PostProcessEffectType.GaussFilter, PPEGaussFilter.PARAM_INTENSITY, true, 0.35 * h, L_BLUR, PPOperators.ADD_RELATIVE);
    }
}

modded class PPERequesterRegistrations {
    override protected void RegisterAdditionalRequesters() {
        super.RegisterAdditionalRequesters();
        PPERequesterBank.RegisterRequester(PPERequester_GebReelAdrenaline);
    }
}
