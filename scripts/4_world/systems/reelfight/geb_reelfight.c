/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// Reel-in minigame (general.json ReelMinigameSettings).
//
// Vanilla fishing is untouched up to the bite: the player holds the use
// button through the wait and releases it while the fish bites
// (ActionFishingNew.OnEndInput, run on client and server at the same
// simulation step). Vanilla decides the catch right there. With the minigame
// on, that release sets the hook and starts a fight instead
// (ActionFishingNew.GebStartFight, geb_actionfishingnew.c):
//
//  - The fishing action keeps running in its "fish biting" loop (vanilla's own
//    CMD_ACTIONFB_FISHING animation; no new animation). Its cycle timer and
//    bite signals freeze (CAContinuousRepeatFishing.Execute).
//  - The server steps the fight below from the player's use button: the
//    synced HumanInputController (IsUseItemButton), and as a fallback the
//    client's own reading, sent as player input user data when it changes
//    (INPUT_UDT_REEL, processed in step with the player's simulation like
//    vanilla's action input). The client never sends anything but the button.
//    The server sends the fight state to that client a few times a second
//    (GebReelNet, Community Framework RPC); the client steps the last state
//    forward with its own button so the bars answer at once, and the HUD
//    (geb_reelhud.c) smooths what it draws.
//  - When the fish is landed, the line snaps or the fish gets away, the server
//    sends the result as a sync juncture (GebReelFight.SJ_REEL_RESULT). The
//    engine applies a juncture on the client and the server at the same
//    simulation step, as vanilla does for SJ_ACTION_INTERRUPT, so both run
//    ActionFishingNew.GebFinishFight together. The server applies the copy
//    its client echoes back, so it only accepts one it sent itself and always
//    uses its own result (OnResultJuncture); a fight whose result never came
//    back is settled when the action ends (ActionFishingNew.OnEnd): a landed fish goes through
//    vanilla's own catch (EvaluateFishingResult: hook-loss roll, the catch
//    from fish.json with bait, weather and temperature, bait removal, wear),
//    and gebsfish's OnEnd still rolls predators and treasure.
//
// With the minigame off nothing here runs.

// The fight's numbers. The browser preview (tools/reelhud/preview.html, its
// const T block) uses the same names and values, so tuning carries over.
class GebReelTuning {
    const float TICK = 0.1;                 // server simulation step, s
    const float SEND_INTERVAL = 0.25;       // server -> client state, s
    const float ZONE_LOW_END = 0.25;        // tension below this = slack zone (yellow on the HUD)
    const float ZONE_RED_START = 0.80;      // tension from here up = snap zone (red); green between
    const float GIVE_UP_TIME = 10.0;        // s with the button released: the fish gets away (the way to give up)
    const float START_TENSION = 0.42;       // the hook set leaves the line in the sweet spot
    const float REEL_SPEED = 0.20;          // progress / s holding in the sweet spot (before the size divisor)
    const float REEL_SIZE_DIV_BASE = 0.85;  // progress speed = REEL_SPEED / (BASE + SPAN x strength)
    const float REEL_SIZE_DIV_SPAN = 1.0;
    const float REEL_MUL_SLACK = 0.0;       // progress multiplier holding in the slack zone (only takes up slack)
    const float REEL_MUL_RED = 0.0;         // ... and in the snap zone: the catch only comes up in the green
    const float REEL_MUL_RUN = -0.1;        // cranking during a run: the drag slips, line goes out
    const float TENSION_RISE = 0.36;        // tension / s holding, x (RISE_BASE + pull) x difficulty
    const float TENSION_RISE_BASE = 0.35;
    const float TENSION_DROP = 0.55;        // tension / s released
    const float TENSION_FLOOR = 0.18;       // released, the fish keeps FLOOR x pull on the line
    const float TENSION_FLOOR_RUN = 0.25;   // ... during a run: RUN + 0.2 x pull
    const float SLIP_RATE = 0.01;           // progress lost / s released, x pull
    const float RUN_SLIP = 0.025;           // extra progress lost / s released during a run, x pull
    const float RUN_INTERVAL_MIN = 4.0;     // s between runs (x (1.3 - 0.5 x strength))
    const float RUN_INTERVAL_MAX = 9.0;
    const float RUN_DURATION_MIN = 1.2;     // s per run (x (0.6 + 0.8 x strength))
    const float RUN_DURATION_MAX = 2.6;
    const float RUN_MIN_STAMINA = 0.15;     // a spent fish stops running
    const float RUN_TENSION_HOLD = 0.25;    // extra tension / s holding during a run, x pull x difficulty
    const float RUN_TENSION_FREE = 0.05;    // extra tension / s released during a run, x pull
    const float STAMINA_DRAIN = 0.09;       // stamina / s at full tension (/(0.5 + strength))
    const float STAMINA_RECOVER = 0.02;     // stamina / s while slack
    const float STAMINA_PULL_MIN = 0.35;    // a spent fish pulls this fraction of a fresh one
    const float PULL_BASE = 0.15;           // pull = BASE + SPAN x strength (x stamina factor)
    const float PULL_SPAN = 0.85;
    const float STRENGTH_KG_EASY = 0.3;     // strength 0 at this full weight or lighter (log scale)
    const float STRENGTH_KG_HARD = 400;     // strength 1 at this weight or heavier
    const float STRENGTH_FIGHTER = 0.15;    // added for sharks, billfish and sturgeon
    const float STRENGTH_JUNK = 0.05;       // a boot or a tin can: dead weight, no runs
    const float RED_COOLDOWN = 3.0;         // the red-zone timer drains this much faster than it fills
    const float MAX_FIGHT = 180;            // s; after this the fish throws the hook (lure kept)
    // client only
    const float PREDICT_MAX = 0.6;          // s a client steps the last server state forward
    const float SMOOTH_RATE = 12.0;         // how fast the drawn bars follow (per s)
    const float CREAK_INTERVAL = 1.1;       // s between line creaks while in the red
}

// general.json ReelMinigameSettings, clamped. A key missing from an existing
// section loads as 0, so 0 falls back to the default where 0 makes no sense.
class GebReelSettings {
    static GebReelMinigameConf Conf() {
        if (!m_gebsConfig || !m_gebsConfig.General)
            return null;
        return m_gebsConfig.General.ReelMinigameSettings;
    }

    static bool Enabled() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return false;
        return conf.ReelMinigameEnable;
    }

    protected static float Positive(float value, float fallback, float lowest, float highest) {
        if (value <= 0)
            return fallback;
        return Math.Clamp(value, lowest, highest);
    }

    static float Difficulty() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return 1.0;
        return Positive(conf.ReelMinigameDifficulty, 1.0, 0.2, 3.0);
    }

    static float Strength() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return 1.0;
        return Positive(conf.ReelMinigameFishStrength, 1.0, 0.1, 3.0);
    }

    static float SnapGrace() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return 1.0;
        return Positive(conf.ReelMinigameSnapGrace, 1.0, 0.2, 10.0);
    }

    static float SnapRodDamage() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return 15.0;
        return Math.Clamp(conf.ReelMinigameSnapRodDamage, 0, 150);
    }

    static bool EscapeEnabled() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return false;
        return conf.ReelMinigameEscapeEnable;
    }

    static float EscapeTime() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return 6.0;
        // No shorter than the longest run (RUN_DURATION_MAX x 1.4, 3.6 s),
        // through which the HUD says to ease off, and no longer than the
        // 10 s anyone gets without the stricter escape.
        return Positive(conf.ReelMinigameEscapeTime, 6.0, 4.0, GebReelTuning.GIVE_UP_TIME);
    }

    // Seconds with the button released before the fish gets away:
    // ReelMinigameEscapeTime with the escape on, otherwise GIVE_UP_TIME, which
    // is how a player gives up a fight (let go and wait).
    static float SlackLimit() {
        if (EscapeEnabled())
            return EscapeTime();
        return GebReelTuning.GIVE_UP_TIME;
    }

    static int Benchmark() {
        GebReelMinigameConf conf = Conf();
        if (!conf || conf.ReelMinigameBenchmark <= 0)
            return 25;
        int step = conf.ReelMinigameBenchmark;
        if (step < 5)
            step = 5;
        if (step > 100)
            step = 100;
        return step;
    }

    static bool Sound() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return true;
        return conf.ReelMinigameSoundEnable;
    }

    static bool Adrenaline() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return true;
        return conf.ReelMinigameAdrenalineEnable;
    }

    static float HudScale() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return 1.0;
        return Positive(conf.ReelMinigameHudScale, 1.0, 0.5, 2.0);
    }

    // The landed fish's weight in kilograms (otherwise pounds).
    static bool MetricUnits() {
        GebReelMinigameConf conf = Conf();
        if (!conf)
            return false;
        return conf.ReelMinigameMetricUnits;
    }
}

// One fight, owned by the fishing action's data (FishingActionData.m_GebReel)
// on each machine. The server's copy is the real one; a client's holds the
// last state the server sent, stepped forward for display.
class GebReelFight {
    // Sync juncture id for the result. In multiplayer the engine sends the id
    // as ONE byte, so it must stay under 256: vanilla's DayZPlayerSyncJunctures
    // use 0-26 (and 200 in developer builds), Expansion 100, other mods seen
    // 42, 205 and 206. Another mod may still pick 173, so the data starts with
    // SJ_REEL_MAGIC and PlayerBase.OnSyncJuncture only takes it when that
    // matches.
    const int SJ_REEL_RESULT = 173;
    const int SJ_REEL_MAGIC = 1195721298;   // "GEBR"
    // Player input user data id for the client's button (vanilla's
    // INPUT_UDT_* run 1-17).
    const int INPUT_UDT_REEL = 27452;
    const float HOLD_RESEND = 0.5;          // s between repeats of a button still held
    const float HOLD_STALE = 2.0;           // s without a repeat before the server counts a held button as let go

    const int RESULT_NONE = 0;
    const int RESULT_LANDED = 1;
    const int RESULT_SNAPPED = 2;
    const int RESULT_ESCAPED = 3;

    // Fight state (GebReelTuning explains each rate).
    float m_Progress;
    float m_Tension;
    float m_Stamina;
    bool m_Run;
    float m_RunLeft;
    float m_NextRun;
    float m_RedTime;
    float m_SlackTime;         // s the button has stayed released (not reeling)
    float m_Time;
    float m_Strength;          // 0 easy .. 1 hardest (up to 1.2 with the fighter bonus or the config)
    bool m_NoRuns;             // junk on the hook

    int m_Result;              // RESULT_*: decided (server), then applied (both)
    bool m_Sent;               // server: the result juncture is on its way
    bool m_Applied;            // GebFinishFight ran on this machine

    // What the HUD shows.
    string m_CatchType;        // classname of what is on the line
    float m_ShownProgress;
    float m_ShownTension;
    float m_Age;               // client: seconds since the hook set (the hint fades)
    float m_ServerProgress;    // client: the last progress the server confirmed
    bool m_HasServerState;

    protected float m_Acc;
    protected float m_SendAcc;
    protected float m_ServerAge;
    protected bool m_SentHold;
    protected bool m_HoldReported;    // the first report has gone (it goes either way)
    protected float m_HoldResend;

    // Both machines, at the hook set.
    void Start(FishingActionData fad) {
        m_Tension = GebReelTuning.START_TENSION;
        m_Stamina = 1.0;
        m_ShownTension = m_Tension;
        // Both machines start from the same state, so a client may step it
        // forward before the server's first update arrives.
        m_HasServerState = true;
        bool junk = false;
        if (fad.m_ContextData) {
            m_CatchType = fad.m_ContextData.GebGetCatchType();
            junk = fad.m_ContextData.GebCatchIsJunk();
        }
        m_Strength = StrengthFor(m_CatchType);
        // Asked of the yield, not the item: the junk Pot is food to the game
        // (Bottle_Base), and an admin's junk.json may hold tins and soda.
        if (junk) {
            m_NoRuns = true;
            m_Strength = GebReelTuning.STRENGTH_JUNK;
        }
        m_NextRun = NextRunInterval() * 0.6;
        if (GebGetDebugLevel() >= 1 && g_Game.IsServer()) {
            float fullKg = FullWeightKg(m_CatchType);
            GebsfishLogger.Debug("Fish on: " + m_CatchType + ", strength " + m_Strength.ToString() + ", full weight " + fullKg.ToString() + " kg.", "ReelFight");
        }
    }

    // ---- strength from the catch's config weight -----------------------------

    // Full catch weight in kg: weight + varQuantityMax x weightPerQuantityUnit,
    // as gebsfish's fish configs are built (data/fish/config.cpp).
    static float FullWeightKg(string type) {
        if (type == "")
            return 0;
        string path = CFG_VEHICLESPATH + " " + type;
        float grams = g_Game.ConfigGetFloat(path + " weight");
        if (g_Game.ConfigIsExisting(path + " varQuantityMax") && g_Game.ConfigIsExisting(path + " weightPerQuantityUnit"))
            grams += g_Game.ConfigGetFloat(path + " varQuantityMax") * g_Game.ConfigGetFloat(path + " weightPerQuantityUnit");
        return grams / 1000.0;
    }

    // Sharks, marlin, sailfish, mahi-mahi and sturgeon fight above their weight.
    static bool IsFighter(string type) {
        if (type == "")
            return false;
        if (g_Game.IsKindOf(type, "geb_Shark_Base") || g_Game.IsKindOf(type, "geb_LargeFish_Base"))
            return true;
        if (g_Game.IsKindOf(type, "geb_LakeSturgeon"))
            return true;
        return false;
    }

    // 0 at STRENGTH_KG_EASY or lighter, 1 at STRENGTH_KG_HARD, on a log scale:
    // a 0.4 kg bluegill is 0.04, a 2 kg bass 0.26, a 23 kg pike 0.60, a 90 kg
    // sturgeon 0.94 with its fighter bonus.
    static float StrengthFor(string type) {
        float kg = FullWeightKg(type);
        if (kg <= 0)
            return 0.3 * GebReelSettings.Strength();
        float lowest = Math.Log2(GebReelTuning.STRENGTH_KG_EASY);
        float highest = Math.Log2(GebReelTuning.STRENGTH_KG_HARD);
        float strength = Math.Clamp((Math.Log2(kg) - lowest) / (highest - lowest), 0, 1);
        if (IsFighter(type))
            strength += GebReelTuning.STRENGTH_FIGHTER;
        strength *= GebReelSettings.Strength();
        return Math.Clamp(strength, 0, 1.2);
    }

    // ---- the simulation -------------------------------------------------------

    protected float StrengthCapped() {
        return Math.Min(m_Strength, 1.0);
    }

    float Pull() {
        float fresh = GebReelTuning.PULL_BASE + GebReelTuning.PULL_SPAN * m_Strength;
        return fresh * (GebReelTuning.STAMINA_PULL_MIN + (1.0 - GebReelTuning.STAMINA_PULL_MIN) * m_Stamina);
    }

    protected float NextRunInterval() {
        float interval = Math.Lerp(GebReelTuning.RUN_INTERVAL_MIN, GebReelTuning.RUN_INTERVAL_MAX, Math.RandomFloat01());
        return interval * (1.3 - 0.5 * StrengthCapped());
    }

    // One step of dt seconds. A client predicting leaves the runs alone: they
    // only ever start and stop on the server.
    void GebSimStep(bool hold, float dt, bool predict) {
        m_Time += dt;
        float capped = StrengthCapped();
        float pull = Pull();
        float difficulty = GebReelSettings.Difficulty();

        if (!predict) {
            if (m_Run) {
                m_RunLeft -= dt;
                if (m_RunLeft <= 0) {
                    m_Run = false;
                    m_NextRun = NextRunInterval();
                }
            } else if (!m_NoRuns && m_Stamina > GebReelTuning.RUN_MIN_STAMINA) {
                m_NextRun -= dt;
                if (m_NextRun <= 0) {
                    m_Run = true;
                    m_RunLeft = Math.Lerp(GebReelTuning.RUN_DURATION_MIN, GebReelTuning.RUN_DURATION_MAX, Math.RandomFloat01()) * (0.6 + 0.8 * capped);
                }
            }
        }

        float tension = m_Tension;
        if (hold) {
            tension += GebReelTuning.TENSION_RISE * difficulty * (GebReelTuning.TENSION_RISE_BASE + pull) * dt;
            if (m_Run)
                tension += GebReelTuning.RUN_TENSION_HOLD * difficulty * pull * dt;
        } else {
            float tensionFloor = GebReelTuning.TENSION_FLOOR * pull;
            if (m_Run) {
                tensionFloor = GebReelTuning.TENSION_FLOOR_RUN + 0.2 * pull;
                tension += GebReelTuning.RUN_TENSION_FREE * pull * dt;
            }
            tension -= GebReelTuning.TENSION_DROP * dt;
            if (tension < tensionFloor)
                tension = Math.Min(tensionFloor, m_Tension + 0.3 * dt);
        }
        m_Tension = Math.Clamp(tension, 0, 1);

        float progress = m_Progress;
        if (hold) {
            float zoneMul = 1.0;
            if (m_Tension < GebReelTuning.ZONE_LOW_END)
                zoneMul = GebReelTuning.REEL_MUL_SLACK;
            else if (m_Tension >= GebReelTuning.ZONE_RED_START)
                zoneMul = GebReelTuning.REEL_MUL_RED;
            if (m_Run)
                zoneMul = GebReelTuning.REEL_MUL_RUN;
            progress += GebReelTuning.REEL_SPEED / (GebReelTuning.REEL_SIZE_DIV_BASE + GebReelTuning.REEL_SIZE_DIV_SPAN * capped) * zoneMul * dt;
        } else {
            float slip = GebReelTuning.SLIP_RATE * pull;
            if (m_Run)
                slip += GebReelTuning.RUN_SLIP * pull;
            progress -= slip * dt;
        }
        m_Progress = Math.Clamp(progress, 0, 1);

        float holdFactor = 0.5;
        if (hold)
            holdFactor = 1.0;
        m_Stamina -= GebReelTuning.STAMINA_DRAIN * m_Tension * holdFactor * dt / (0.5 + capped);
        if (m_Tension < GebReelTuning.ZONE_LOW_END)
            m_Stamina += GebReelTuning.STAMINA_RECOVER * dt;
        m_Stamina = Math.Clamp(m_Stamina, 0, 1);

        if (m_Tension >= GebReelTuning.ZONE_RED_START)
            m_RedTime += dt;
        else
            m_RedTime = Math.Max(0, m_RedTime - GebReelTuning.RED_COOLDOWN * dt);
        // Not reeling at all (a fish's runs keep a released line taut, so this
        // goes by the button, not the tension).
        if (!hold)
            m_SlackTime += dt;
        else
            m_SlackTime = 0;
    }

    int Outcome() {
        if (m_Progress >= 1.0)
            return RESULT_LANDED;
        if (m_RedTime >= GebReelSettings.SnapGrace())
            return RESULT_SNAPPED;
        if (m_SlackTime >= GebReelSettings.SlackLimit())
            return RESULT_ESCAPED;
        if (m_Time >= GebReelTuning.MAX_FIGHT)
            return RESULT_ESCAPED;
        return RESULT_NONE;
    }

    // Server (and offline play), every simulation step of the fishing action.
    void ServerUpdate(FishingActionData fad, float dt) {
        if (m_Sent || m_Applied)
            return;
        PlayerBase player = fad.m_Player;
        if (!player)
            return;
        // The button: offline, read here (LocalHold, which counts as released
        // while a menu is open). On a server, the client's own report once one
        // has come in (it is menu-aware too, and arrives in step with the
        // player's input); until then the synced input controller. A held
        // button the client stops repeating counts as let go: its client is
        // gone (a disconnect), and the line goes slack rather than being
        // reeled on into a snap.
        bool hold = false;
        if (!g_Game.IsMultiplayer()) {
            hold = LocalHold(player);
        } else if (player.m_GebReelHoldKnown) {
            hold = player.m_GebReelHold && g_Game.GetTime() - player.m_GebReelHoldAt <= HOLD_STALE * 1000;
        } else {
            HumanInputController input = player.GetInputController();
            if (input && input.IsUseItemButton())
                hold = true;
        }

        // A long hitch steps at most half a second.
        m_Acc += Math.Min(dt, 0.5);
        while (m_Acc >= GebReelTuning.TICK) {
            m_Acc -= GebReelTuning.TICK;
            GebSimStep(hold, GebReelTuning.TICK, false);
            int outcome = Outcome();
            if (outcome != RESULT_NONE) {
                SendResult(player, outcome);
                return;
            }
        }

        if (g_Game.IsMultiplayer()) {
            m_SendAcc += dt;
            if (m_SendAcc >= GebReelTuning.SEND_INTERVAL) {
                m_SendAcc = 0;
                GebReelNet.SendState(player, this);
            }
        }
    }

    // The result goes out as a sync juncture, applied on the client and here
    // at the same simulation step (PlayerBase.OnSyncJuncture). Offline the
    // engine runs it at once, inside SendSyncJuncture.
    protected void SendResult(PlayerBase player, int outcome) {
        m_Sent = true;
        m_Result = outcome;
        if (g_Game.IsMultiplayer())
            GebReelNet.SendState(player, this);
        if (GebGetDebugLevel() >= 1)
            GebsfishLogger.Debug("Fight over after " + m_Time.ToString() + " s: result " + outcome.ToString() + " (1 landed, 2 line snapped, 3 got away), progress " + m_Progress.ToString() + ", tension " + m_Tension.ToString() + ".", "ReelFight");
        ScriptJunctureData ctx = new ScriptJunctureData;
        ctx.Write(SJ_REEL_MAGIC);
        ctx.Write(outcome);
        player.SendSyncJuncture(SJ_REEL_RESULT, ctx);
    }

    // ---- client ---------------------------------------------------------------

    // A state from the server (GebReelNet.ReelState).
    void ApplyServerState(float progress, float tension, float stamina, int flags) {
        if (m_Applied)
            return;
        m_Progress = progress;
        m_Tension = tension;
        m_Stamina = stamina;
        m_Run = false;
        if (flags & 1)
            m_Run = true;
        m_ServerProgress = progress;
        m_ServerAge = 0;
        m_Acc = 0;
        m_HasServerState = true;
    }

    // Client, every frame while the fight runs. A multiplayer client steps the
    // last server state forward with its own button for up to PREDICT_MAX
    // seconds; the next state from the server replaces it. Offline the state
    // is the real one already.
    void ClientTick(float dt, bool hold) {
        m_Age += dt;
        if (!g_Game.IsServer() && !m_Applied && m_HasServerState) {
            m_ServerAge += dt;
            if (m_ServerAge <= GebReelTuning.PREDICT_MAX) {
                m_Acc += dt;
                while (m_Acc >= GebReelTuning.TICK) {
                    m_Acc -= GebReelTuning.TICK;
                    GebSimStep(hold, GebReelTuning.TICK, true);
                }
            }
        }
        float follow = Math.Clamp(dt * GebReelTuning.SMOOTH_RATE, 0, 1);
        m_ShownProgress += (m_Progress - m_ShownProgress) * follow;
        m_ShownTension += (m_Tension - m_ShownTension) * follow;
    }

    // The local player's use button: the input controller, or the key itself
    // (the same button vanilla's fishing uses, UADefaultAction). Any menu open
    // (inventory, chat, map, pause) counts as released: clicks there must
    // never reel.
    static bool LocalHold(PlayerBase player) {
        if (!player)
            return false;
        if (g_Game.GetUIManager() && g_Game.GetUIManager().GetMenu())
            return false;
        HumanInputController input = player.GetInputController();
        if (input && input.IsUseItemButton())
            return true;
        UAInputAPI inputApi = GetUApi();
        if (inputApi) {
            UAInput useInput = inputApi.GetInputByID(UADefaultAction);
            if (useInput && useInput.LocalValue() > 0.5)
                return true;
        }
        return false;
    }

    // Multiplayer client: send the button to the server when it changes (a
    // change that can't be stored this frame goes the next), and while it is
    // held again every HOLD_RESEND seconds, which tells the server the client
    // is still there (HOLD_STALE). A released button isn't repeated: a frame
    // carries one such message, and vanilla needs it for inventory moves and
    // action interrupts.
    void ClientSendHold(bool hold, float dt) {
        if (!g_Game.IsMultiplayer() || g_Game.IsServer() || m_Applied)
            return;
        m_HoldResend -= dt;
        if (m_HoldReported && hold == m_SentHold && (!hold || m_HoldResend > 0))
            return;
        if (!ScriptInputUserData.CanStoreInputUserData())
            return;
        ScriptInputUserData ctx = new ScriptInputUserData;
        ctx.Write(INPUT_UDT_REEL);
        ctx.Write(hold);
        ctx.Send();
        m_SentHold = hold;
        m_HoldReported = true;
        m_HoldResend = HOLD_RESEND;
    }

    // The progress the server has confirmed (offline: the real one), for the
    // benchmark clicks, which must not sound on a prediction.
    float ConfirmedProgress() {
        if (g_Game.IsServer())
            return m_Progress;
        return m_ServerProgress;
    }

    // The local player's fight, if one is running.
    static GebReelFight ForLocalPlayer() {
        PlayerBase player = PlayerBase.Cast(g_Game.GetPlayer());
        if (!player || !player.GetActionManager())
            return null;
        FishingActionData fad = FishingActionData.Cast(player.GetActionManager().GebGetCurrentActionData());
        if (!fad)
            return null;
        return fad.m_GebReel;
    }

    // PlayerBase.OnSyncJuncture (after SJ_REEL_MAGIC), on the client and the
    // server. A multiplayer server applies the copy its client echoes back, so
    // it only accepts the juncture once it has sent one itself, and always
    // goes by its own result: a modified client can't report a catch.
    static void OnResultJuncture(PlayerBase player, ParamsReadContext ctx) {
        int outcome;
        if (!ctx.Read(outcome))
            return;
        if (!player.GetActionManager())
            return;
        FishingActionData fad = FishingActionData.Cast(player.GetActionManager().GebGetCurrentActionData());
        if (!fad || !fad.m_GebReel)
            return;
        if (g_Game.IsServer() && g_Game.IsMultiplayer()) {
            if (!fad.m_GebReel.m_Sent)
                return;
            outcome = fad.m_GebReel.m_Result;
        }
        ActionFishingNew action = ActionFishingNew.Cast(fad.m_Action);
        if (action)
            action.GebFinishFight(fad, outcome);
    }
}

// The fishing action's data is kept by the action manager alone.
modded class ActionManagerBase {
    ActionData GebGetCurrentActionData() {
        return m_CurrentActionData;
    }
}

// Server -> client messages for the fight (Community Framework RPCs).
// Registered on every machine in MissionBase.OnInit (geb_missionbase.c).
class GebReelNet {
    protected static ref GebReelNet s_Instance;

    static void Register() {
        if (!s_Instance)
            s_Instance = new GebReelNet();
        GetRPCManager().AddRPC("gebsfish", "ReelState", s_Instance, SingleplayerExecutionType.Client);
        GetRPCManager().AddRPC("gebsfish", "ReelCatch", s_Instance, SingleplayerExecutionType.Client);
    }

    // Unreliable: a lost one is replaced a quarter of a second later.
    static void SendState(PlayerBase player, GebReelFight fight) {
        if (!player || !player.GetIdentity() || !fight)
            return;
        int flags = 0;
        if (fight.m_Run)
            flags = flags | 1;
        Param4<float, float, float, int> data = new Param4<float, float, float, int>(fight.m_Progress, fight.m_Tension, fight.m_Stamina, flags);
        GetRPCManager().SendRPC("gebsfish", "ReelState", data, false, player.GetIdentity(), player);
    }

    // After a landed fish has spawned: its class and weight, for the HUD.
    static void SendCatch(PlayerBase player, string type, float kg) {
        if (!player || !player.GetIdentity())
            return;
        Param2<string, float> data = new Param2<string, float>(type, kg);
        GetRPCManager().SendRPC("gebsfish", "ReelCatch", data, true, player.GetIdentity(), player);
    }

    void ReelState(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target) {
        if (type != CallType.Client)
            return;
        Param4<float, float, float, int> data;
        if (!ctx.Read(data))
            return;
        GebReelFight fight = GebReelFight.ForLocalPlayer();
        if (fight)
            fight.ApplyServerState(data.param1, data.param2, data.param3, data.param4);
    }

    void ReelCatch(CallType type, ParamsReadContext ctx, PlayerIdentity sender, Object target) {
        if (type != CallType.Client)
            return;
        Param2<string, float> data;
        if (!ctx.Read(data))
            return;
        GebReelHud.Get().SetCatch(data.param1, data.param2);
    }
}
