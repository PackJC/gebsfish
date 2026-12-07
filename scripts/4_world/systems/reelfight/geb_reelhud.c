/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// The reel-in minigame's HUD (client only): two bars low in the middle of the
// screen, above the quickbar, with no panel behind them.
//  - REEL: the catch's progress, blue, with the percentage on the right and a
//    dark notch at each benchmark. While the fish runs the fill turns orange
//    and the label says so ("FISH IS RUNNING · EASE OFF").
//  - TENSION: the three zones as segments of one bar, yellow slack, green sweet
//    spot (the only place the catch comes up) and red snap, the one the
//    tension is in lit and the others dim, a small white fish (the mod's bass
//    icon) riding along it, and that zone's word on the right in its colour.
//    The red pulses.
//  - A hint under the bars for the first few seconds, each line after the use
//    button's icon (vanilla's left mouse button, as on its own action prompts,
//    or the bound gamepad button), and a centred result line when the fight
//    ends, with a short rule in its colour under the title.
// The bars lie on dark see-through tracks and the text has a soft shadow, so
// it reads over sky, water and snow. It also drives the adrenaline rush on
// screen (PPERequester_GebReelAdrenaline, scripts/3_game) and its heartbeat.
//
// Built from script: gebsfish packs no .layout files. Every piece is an
// ImageWidget with no texture, which draws a plain quad in its colour
// (vanilla draws the rule lines on its loading screen that way), vanilla's
// soft white circle (set:dayz_gui image:circle, the dot on the inventory's
// item health marks) tinted by SetColor, an icon from an imageset (the fish,
// the mouse button), or a TextWidget. A rounded bar is a
// quad between two half circles (GebReelPill). Sizes are 1080p pixels times
// screen height / 1080 times ReelMinigameHudScale, so it looks the same at
// 1080p and 1440p.
//
// It ticks itself from the GUI update queue and draws whatever the local
// player's fishing action holds, so it disappears with the action: when the
// fight ends (after its result line), when the player dies or is
// interrupted, and with the mission on disconnect (MissionBase destroys it).
// It also hides while any menu is open.

// Style, sizes in 1080p pixels. The browser preview (tools/reelhud/preview.html,
// its const S block) uses the same names and values.
class GebReelHudStyle {
    const float OPACITY = 0.96;         // whole HUD
    const float RESULT_BARS = 0.55;     // the bars' opacity under the result line
    const float MUTED_ALPHA = 0.85;     // REEL / TENSION
    const float TRACK_ALPHA = 0.45;     // the dark see-through track under each bar and zone
    const float NOTCH = 2;              // the dark benchmark marks across the reel bar
    const float NOTCH_ALPHA = 0.55;
    const float BAND_GAP = 3;           // between the tension zones
    const float BAND_DIM = 0.38;        // a zone the tension is not in
    const float BAND_LIT = 0.95;        // the zone it is in
    const float FISH = 72;              // the tension marker: the mod's bass icon, its square cell
    const float FISH_BODY = 0.8;        // the fish's length in its cell
    const float FISH_OUTLINE = 1.5;     // its dark outline: four dark copies this far off
    const float FISH_OUTLINE_ALPHA = 0.45;
    // placing: bottom centre, above the quickbar
    const float BAR_W = 560;            // both bars' length
    const float BOTTOM = 198;           // screen bottom to the tension bar's bottom edge
    const float ROW = 30;               // a label row
    const float ROW_GAP = 6;            // label row to its bar
    const float BARS_GAP = 18;          // reel bar to the tension label row
    const float REEL_H = 10;
    const float TENS_H = 12;
    const float HINT_GAP = 26;          // tension bar to the hint row
    const float MOUSE_ICON = 26;        // the hint's button icon
    const float ICON_SHADOW = 1.5;      // its dark copy below it
    const float ICON_SHADOW_ALPHA = 0.6;
    const float HINT_ICON_GAP = 9;      // icon to its words
    const float HINT_GROUP_GAP = 46;    // between "hold" and "release"
    // text heights
    const float LABEL_PX = 15;          // REEL / TENSION
    const float VALUE_PX = 22;          // the reel percentage
    const float STATUS_PX = 16;         // the tension zone's word
    const float HINT_PX = 17;
    const float FLASH_PX = 58;          // the result title ...
    const float FLASH_SUB_PX = 23;      // ... and the line under it
    const float FLASH_Y = 215;          // the title's top, above the screen's middle
    const float FLASH_RULE_W = 88;
    const float FLASH_RULE_H = 3;
    const float FLASH_RULE_ALPHA = 0.55; // the rule when white (got away, shook the hook)
    // timing
    const float HINT_SECONDS = 5.0;     // the hint shows this long, then fades over HINT_FADE
    const float HINT_FADE = 1.0;
    const float FLASH_SECONDS = 3.0;    // the centred result line stays this long, then the HUD goes
    const float FLASH_FADE = 0.4;
    const float PULSE_HZ = 3.0;         // red pulse speed
    // the adrenaline rush (general.json ReelMinigameAdrenalineEnable)
    const float RUSH_RISE = 1.5;        // per s while the tension is in the red
    const float RUSH_FALL = 0.45;       // per s once it is out
    const float HIT_FALL = 0.7;         // a snap's jolt fades this much per s
    const float BPM_CALM = 90;          // the heart at the first touch of red ...
    const float BPM_RACING = 150;       // ... and at a full rush
    const float BEAT_WIDTH = 0.12;      // s each thump of a beat shows on screen
    const float DUB_DELAY = 0.17;       // s from the "lub" to the "dub", as in geb_heartbeat.ogg
    const float TEXT_PROPORTION = 0.75; // text height / widget height
    const float DISC_CORE = 0.875;      // vanilla's circle is this opaque inside (its rim a little more)
    const int MAX_NOTCHES = 19;         // benchmark 5 % = 19 notches
}

// Colours.
class GebReelColors {
    static int Text() {
        return ARGB(255, 243, 246, 248);
    }

    static int Muted() {
        return ARGB(255, 221, 230, 236);
    }

    static int Reel() {
        return ARGB(255, 93, 185, 240);
    }

    static int Run() {
        return ARGB(255, 255, 158, 69);
    }

    // A tension zone: 0 slack (yellow), 1 sweet spot (green), 2 snap (red).
    static int Zone(int zone) {
        if (zone == 0)
            return ARGB(255, 245, 200, 76);
        if (zone == 2)
            return ARGB(255, 255, 91, 91);
        return ARGB(255, 79, 214, 139);
    }
}

// Draw order: a higher sort draws on top (vanilla lifts its mouse cursor
// with SetSort(1024)).
class GebReelSort {
    const int TRACK = 1;
    const int FILL = 2;
    const int NOTCH = 4;
    const int OUTLINE = 5;              // the fish's and the button icon's dark copies
    const int ICON = 6;                 // the fish and the button icon
    const int TEXT = 8;
}

// The widgets the HUD is made of, and placing them.
class GebReelWidgets {
    static const string CIRCLE_IMAGE = "set:dayz_gui image:circle";
    static const string FISH_IMAGE = "set:gebsfish image:fishmount";      // gui/gebsfish.imageset: a white bass facing right
    static const string MOUSE_IMAGE = "set:dayz_gui image:left_mouse";    // vanilla's own prompt for the use button

    // A plain quad.
    static ImageWidget NewRect(Widget parent, int sort) {
        Widget w = g_Game.GetWorkspace().CreateWidget(ImageWidgetTypeID, 0, 0, 1, 1, WidgetFlags.VISIBLE | WidgetFlags.HEXACTPOS | WidgetFlags.VEXACTPOS | WidgetFlags.HEXACTSIZE | WidgetFlags.VEXACTSIZE | WidgetFlags.IGNOREPOINTER, ARGB(255, 255, 255, 255), sort, parent);
        return ImageWidget.Cast(w);
    }

    // An image from an imageset, blended by its own alpha and stretched to
    // the widget like the inventory's health marks (mode blend, src alpha,
    // clamp, stretch_w_h); SetColor tints it.
    static ImageWidget NewImage(Widget parent, int sort, string image) {
        Widget w = g_Game.GetWorkspace().CreateWidget(ImageWidgetTypeID, 0, 0, 1, 1, WidgetFlags.VISIBLE | WidgetFlags.HEXACTPOS | WidgetFlags.VEXACTPOS | WidgetFlags.HEXACTSIZE | WidgetFlags.VEXACTSIZE | WidgetFlags.IGNOREPOINTER | WidgetFlags.BLEND | WidgetFlags.SOURCEALPHA | WidgetFlags.NOWRAP | WidgetFlags.STRETCH, ARGB(255, 255, 255, 255), sort, parent);
        ImageWidget icon = ImageWidget.Cast(w);
        if (icon) {
            icon.LoadImageFile(0, image);
            icon.SetImage(0);
        }
        return icon;
    }

    // Vanilla's soft white circle.
    static ImageWidget NewDisc(Widget parent, int sort) {
        return GebReelWidgets.NewImage(parent, sort, GebReelWidgets.CIRCLE_IMAGE);
    }

    // An empty frame that cuts off whatever of its children lies outside it.
    static Widget NewClip(Widget parent, int sort) {
        return g_Game.GetWorkspace().CreateWidget(FrameWidgetTypeID, 0, 0, 1, 1, WidgetFlags.VISIBLE | WidgetFlags.HEXACTPOS | WidgetFlags.VEXACTPOS | WidgetFlags.HEXACTSIZE | WidgetFlags.VEXACTSIZE | WidgetFlags.IGNOREPOINTER | WidgetFlags.CLIPCHILDREN, ARGB(255, 255, 255, 255), sort, parent);
    }

    static void PlaceRect(Widget w, float x, float y, float width, float height, int color, float alpha) {
        if (!w)
            return;
        if (width <= 0 || height <= 0 || alpha <= 0) {
            w.Show(false);
            return;
        }
        w.SetPos(x, y);
        w.SetSize(width, height);
        w.SetColor(color);
        w.SetAlpha(alpha);
        w.Show(true);
    }

    // An empty frame (a clip), only moved and shown.
    static void PlaceFrame(Widget w, float x, float y, float width, float height) {
        if (!w)
            return;
        if (width <= 0 || height <= 0) {
            w.Show(false);
            return;
        }
        w.SetPos(x, y);
        w.SetSize(width, height);
        w.Show(true);
    }
}

// A bar along its longer side: a plain quad with a half circle at either end
// or both, each of them vanilla's circle in a frame that clips it to one
// half, so nothing overlaps and a see-through bar is the same opacity all
// along. Shorter than it is thick, its ends squeeze into a half ellipse. The
// start is the left end, or the bottom when upright; an end that is not
// rounded is square.
class GebReelPill: Managed {
    protected Widget m_ClipStart;
    protected Widget m_ClipEnd;
    protected ImageWidget m_DiscStart;
    protected ImageWidget m_DiscEnd;
    protected ImageWidget m_Mid;
    protected bool m_RoundStart;
    protected bool m_RoundEnd;

    void GebReelPill(Widget parent, int sort, bool roundStart = true, bool roundEnd = true) {
        m_RoundStart = roundStart;
        m_RoundEnd = roundEnd;
        m_ClipStart = GebReelWidgets.NewClip(parent, sort);
        m_ClipEnd = GebReelWidgets.NewClip(parent, sort);
        m_DiscStart = GebReelWidgets.NewDisc(m_ClipStart, sort);
        m_DiscEnd = GebReelWidgets.NewDisc(m_ClipEnd, sort);
        m_Mid = GebReelWidgets.NewRect(parent, sort);
    }

    void Place(float x, float y, float width, float height, int color, float alpha) {
        if (width <= 0 || height <= 0 || alpha <= 0) {
            Hide();
            return;
        }
        float discAlpha = Math.Min(1, alpha / GebReelHudStyle.DISC_CORE);
        float cap;
        float capStart = 0;
        float capEnd = 0;
        if (width >= height) {
            cap = Math.Min(height / 2, width / 2);
            if (m_RoundStart)
                capStart = cap;
            if (m_RoundEnd)
                capEnd = cap;
            PlaceCap(m_ClipStart, m_DiscStart, m_RoundStart, x, y, cap, height, 0, 0, 2 * cap, height, color, discAlpha);
            PlaceCap(m_ClipEnd, m_DiscEnd, m_RoundEnd, x + width - cap, y, cap, height, -cap, 0, 2 * cap, height, color, discAlpha);
            GebReelWidgets.PlaceRect(m_Mid, x + capStart, y, width - capStart - capEnd, height, color, alpha);
        } else {
            cap = Math.Min(width / 2, height / 2);
            if (m_RoundStart)
                capStart = cap;
            if (m_RoundEnd)
                capEnd = cap;
            PlaceCap(m_ClipEnd, m_DiscEnd, m_RoundEnd, x, y, width, cap, 0, 0, width, 2 * cap, color, discAlpha);
            PlaceCap(m_ClipStart, m_DiscStart, m_RoundStart, x, y + height - cap, width, cap, 0, -cap, width, 2 * cap, color, discAlpha);
            GebReelWidgets.PlaceRect(m_Mid, x, y + capEnd, width, height - capStart - capEnd, color, alpha);
        }
    }

    // One rounded end: the clip at (x, y, w, h), its disc at (dx, dy, dw, dh)
    // inside it.
    protected static void PlaceCap(Widget clip, ImageWidget disc, bool shown, float x, float y, float w, float h, float dx, float dy, float dw, float dh, int color, float alpha) {
        if (!clip)
            return;
        if (!shown) {
            clip.Show(false);
            return;
        }
        GebReelWidgets.PlaceFrame(clip, x, y, w, h);
        GebReelWidgets.PlaceRect(disc, dx, dy, dw, dh, color, alpha);
    }

    void Hide() {
        if (m_ClipStart)
            m_ClipStart.Show(false);
        if (m_ClipEnd)
            m_ClipEnd.Show(false);
        if (m_Mid)
            m_Mid.Show(false);
    }
}

// Managed, like vanilla's GUI-queue users (it inserts its Tick there).
class GebReelHud: Managed {
    protected static ref GebReelHud s_Instance;

    protected Widget m_Root;
    protected ref GebReelPill m_ReelTrack;
    protected ref GebReelPill m_ReelFill;
    protected ref array<ImageWidget> m_Notches;
    protected ref array<ref GebReelPill> m_ZoneTracks;  // per zone: its dark track ...
    protected ref array<ref GebReelPill> m_ZoneFills;   // ... and its colour on top
    protected ref array<ImageWidget> m_FishOutline;     // four dark copies of the fish ...
    protected ImageWidget m_Fish;                       // ... and the white fish on them
    protected ImageWidget m_IconHold;                   // the button icon before each hint line ...
    protected ImageWidget m_IconHoldShadow;             // ... and its dark copy
    protected ImageWidget m_IconRelease;
    protected ImageWidget m_IconReleaseShadow;
    protected string m_ButtonIcon;                      // the image the button icons show
    protected ref GebReelPill m_FlashRule;
    protected TextWidget m_TextReel;
    protected TextWidget m_TextReelValue;
    protected TextWidget m_TextTension;
    protected TextWidget m_TextTensionValue;
    protected TextWidget m_TextHold;
    protected TextWidget m_TextRelease;
    protected TextWidget m_TextFlash;
    protected TextWidget m_TextFlashSub;

    protected float m_Clock;
    protected bool m_InFight;
    protected int m_LastBenchmark;
    protected float m_CreakCooldown;
    protected float m_FlashTime = -1;
    protected int m_FlashResult;
    protected bool m_FlashCaught;       // landed AND the catch came up (vanilla's hook-loss roll can still lose it)
    protected float m_FrozenProgress;
    protected float m_FrozenTension;
    protected bool m_Running;           // the fish is making a run
    protected float m_Age;
    protected string m_FightType;
    protected string m_CatchType;
    protected float m_CatchKg;
    protected float m_Rush;             // adrenaline 0..1
    protected float m_Hit;              // what is left of a snap's jolt, 0..1
    protected float m_BeatTime = -1;    // s into the current heartbeat; -1 = the heart is calm
    protected bool m_RushShown;         // the screen effect has been started and not stopped since

    static GebReelHud Get() {
        if (!s_Instance)
            s_Instance = new GebReelHud();
        return s_Instance;
    }

    static void Destroy() {
        s_Instance = null;
    }

    void GebReelHud() {
        Build();
        g_Game.GetUpdateQueue(CALL_CATEGORY_GUI).Insert(Tick);
    }

    void ~GebReelHud() {
        StopRush();
        if (g_Game && g_Game.GetUpdateQueue(CALL_CATEGORY_GUI))
            g_Game.GetUpdateQueue(CALL_CATEGORY_GUI).Remove(Tick);
        if (m_Root)
            m_Root.Unlink();
    }

    // ---- building ---------------------------------------------------------

    protected void Build() {
        m_Root = g_Game.GetWorkspace().CreateWidget(FrameWidgetTypeID, 0, 0, 1, 1, WidgetFlags.VISIBLE | WidgetFlags.HEXACTPOS | WidgetFlags.VEXACTPOS | WidgetFlags.IGNOREPOINTER, ARGB(255, 255, 255, 255), 1);
        m_Notches = new array<ImageWidget>();
        m_ZoneTracks = new array<ref GebReelPill>();
        m_ZoneFills = new array<ref GebReelPill>();

        m_ReelTrack = new GebReelPill(m_Root, GebReelSort.TRACK);
        m_ReelFill = new GebReelPill(m_Root, GebReelSort.FILL);
        int i;
        for (i = 0; i < GebReelHudStyle.MAX_NOTCHES; i++)
            m_Notches.Insert(GebReelWidgets.NewRect(m_Root, GebReelSort.NOTCH));
        // the slack zone is round at the bar's start, the snap zone at its end
        for (i = 0; i < 3; i++) {
            bool roundStart = (i == 0);
            bool roundEnd = (i == 2);
            m_ZoneTracks.Insert(new GebReelPill(m_Root, GebReelSort.TRACK, roundStart, roundEnd));
            m_ZoneFills.Insert(new GebReelPill(m_Root, GebReelSort.FILL, roundStart, roundEnd));
        }
        m_FishOutline = new array<ImageWidget>();
        for (i = 0; i < 4; i++)
            m_FishOutline.Insert(GebReelWidgets.NewImage(m_Root, GebReelSort.OUTLINE, GebReelWidgets.FISH_IMAGE));
        m_Fish = GebReelWidgets.NewImage(m_Root, GebReelSort.ICON, GebReelWidgets.FISH_IMAGE);
        m_ButtonIcon = GebReelWidgets.MOUSE_IMAGE;
        m_IconHoldShadow = GebReelWidgets.NewImage(m_Root, GebReelSort.OUTLINE, m_ButtonIcon);
        m_IconHold = GebReelWidgets.NewImage(m_Root, GebReelSort.ICON, m_ButtonIcon);
        m_IconReleaseShadow = GebReelWidgets.NewImage(m_Root, GebReelSort.OUTLINE, m_ButtonIcon);
        m_IconRelease = GebReelWidgets.NewImage(m_Root, GebReelSort.ICON, m_ButtonIcon);
        m_FlashRule = new GebReelPill(m_Root, GebReelSort.FILL);

        m_TextReel = NewText(0, true);
        m_TextReelValue = NewText(2, true);
        m_TextTension = NewText(0, true);
        m_TextTensionValue = NewText(2, true);
        m_TextHold = NewText(0, false);
        m_TextRelease = NewText(0, false);
        m_TextFlash = NewText(1, true);
        m_TextFlashSub = NewText(1, false);

        if (m_Root)
            m_Root.Show(false);
    }

    // align: 0 left, 1 centre, 2 right. No outline to speak of: a soft shadow
    // under the text, and a faint dark edge for snow and bright sky.
    protected TextWidget NewText(int align, bool bold) {
        Widget w = g_Game.GetWorkspace().CreateWidget(TextWidgetTypeID, 0, 0, 100, 20, WidgetFlags.VISIBLE | WidgetFlags.HEXACTPOS | WidgetFlags.VEXACTPOS | WidgetFlags.HEXACTSIZE | WidgetFlags.VEXACTSIZE | WidgetFlags.IGNOREPOINTER | WidgetFlags.VCENTER, ARGB(255, 255, 255, 255), GebReelSort.TEXT, m_Root);
        TextWidget text = TextWidget.Cast(w);
        if (!text)
            return null;
        if (align == 1)
            text.SetFlags(WidgetFlags.CENTER);
        else if (align == 2)
            text.SetFlags(WidgetFlags.RALIGN);
        text.SetTextProportion(GebReelHudStyle.TEXT_PROPORTION);
        text.SetOutline(1, ARGB(60, 0, 0, 0));
        text.SetShadow(2, ARGB(255, 0, 0, 0), 0.8, 0, 1);
        text.SetBold(bold);
        return text;
    }

    // ---- placing ----------------------------------------------------------

    // anchorX is the left edge, the centre or the right edge per the widget's
    // alignment; top is the top of the text's box, which is fontPx /
    // TEXT_PROPORTION high with the text centred in it, as in the preview.
    protected void PlaceText(TextWidget w, int align, float anchorX, float top, float fontPx, float boxWidth, string text, int color, float alpha) {
        if (!w)
            return;
        if (text == "" || alpha <= 0) {
            w.Show(false);
            return;
        }
        float height = fontPx / GebReelHudStyle.TEXT_PROPORTION;
        float left = anchorX;
        if (align == 1)
            left = anchorX - boxWidth / 2;
        else if (align == 2)
            left = anchorX - boxWidth;
        w.SetPos(left, top);
        w.SetSize(boxWidth, height);
        w.SetText(text);
        w.SetColor(color);
        w.SetAlpha(alpha);
        w.Show(true);
    }

    // How wide a placed text is drawn, in pixels; an estimate if the engine
    // can't say yet.
    protected static float TextWidth(TextWidget w, string text, float fontPx) {
        if (!w || text == "")
            return 0;
        int sx;
        int sy;
        w.GetTextSize(sx, sy);
        if (sx > 0)
            return sx;
        return text.Length() * fontPx * 0.55;
    }

    // The top of a text box of fontPx so its baseline lines up with that of
    // another box of otherPx at otherTop (both centre their text).
    protected static float BaselineTop(float otherTop, float otherPx, float fontPx) {
        float proportion = GebReelHudStyle.TEXT_PROPORTION;
        return otherTop + otherPx / proportion / 2 + 0.36 * (otherPx - fontPx) - fontPx / proportion / 2;
    }

    // ---- the frame --------------------------------------------------------

    void Tick(float timeslice) {
        if (!m_Root)
            return;
        m_Clock += timeslice;
        PlayerBase player = PlayerBase.Cast(g_Game.GetPlayer());
        if (!player || !player.IsAlive()) {
            m_InFight = false;
            m_FlashTime = -1;
            StopRush();
            m_Root.Show(false);
            return;
        }

        GebReelFight fight = GebReelFight.ForLocalPlayer();
        if (fight && !fight.m_Applied) {
            if (!m_InFight)
                BeginFight(fight);
            bool hold = GebReelFight.LocalHold(player);
            fight.ClientSendHold(hold, timeslice);
            fight.ClientTick(timeslice, hold);
            Feedback(fight, player, timeslice);
            UpdateRush(timeslice, fight.m_ShownTension >= GebReelTuning.ZONE_RED_START, player);
            m_FrozenProgress = fight.m_ShownProgress;
            m_FrozenTension = fight.m_ShownTension;
            m_Running = fight.m_Run;
            m_Age = fight.m_Age;
            Draw(true);
            return;
        }

        m_InFight = false;
        UpdateRush(timeslice, false, player);
        if (m_FlashTime >= 0) {
            m_FlashTime += timeslice;
            if (m_FlashTime >= GebReelHudStyle.FLASH_SECONDS) {
                m_FlashTime = -1;
                m_Root.Show(false);
                return;
            }
            Draw(false);
            return;
        }
        m_Root.Show(false);
    }

    protected void BeginFight(GebReelFight fight) {
        m_InFight = true;
        m_LastBenchmark = 0;
        m_CreakCooldown = 0;
        m_FlashTime = -1;
        m_Running = false;
        m_FightType = fight.m_CatchType;
        m_CatchType = "";
        m_CatchKg = 0;
        UpdateButtonIcon();
    }

    // The use button's icon, picked as vanilla's action prompts pick theirs:
    // on mouse and keyboard the left mouse button (vanilla's prompt for the
    // use action shows that icon whatever the binding), on a gamepad the
    // button the use action is bound to.
    protected void UpdateButtonIcon() {
        string icon = GebReelWidgets.MOUSE_IMAGE;
        Input input = g_Game.GetInput();
        if (input && (input.GetCurrentInputDevice() == EInputDeviceType.CONTROLLER || !input.IsEnabledMouseAndKeyboardEvenOnServer())) {
            array<string> icons = InputUtils.GetButtonIconPathFromInput("UADefaultAction", EUAINPUT_DEVICE_CONTROLLER);
            if (icons && icons.Count() > 0 && icons[0] != "")
                icon = icons[0];
        }
        if (icon == m_ButtonIcon)
            return;
        m_ButtonIcon = icon;
        LoadIcon(m_IconHold, icon);
        LoadIcon(m_IconHoldShadow, icon);
        LoadIcon(m_IconRelease, icon);
        LoadIcon(m_IconReleaseShadow, icon);
    }

    protected static void LoadIcon(ImageWidget w, string image) {
        if (!w)
            return;
        w.LoadImageFile(0, image);
        w.SetImage(0);
    }

    // Benchmark clicks (on the progress the server confirmed) and the line's
    // creak while the tension is in the red, at the player, on this machine.
    protected void Feedback(GebReelFight fight, PlayerBase player, float timeslice) {
        int step = GebReelSettings.Benchmark();
        int reached = Math.Floor(fight.ConfirmedProgress() * 100.0 / step + 0.0001);
        if (reached > m_LastBenchmark) {
            m_LastBenchmark = reached;
            PlaySound(player, "geb_ReelClick_SoundSet");
        }
        m_CreakCooldown -= timeslice;
        if (fight.m_ShownTension >= GebReelTuning.ZONE_RED_START && m_CreakCooldown <= 0) {
            m_CreakCooldown = GebReelTuning.CREAK_INTERVAL;
            PlaySound(player, "geb_LineCreak_SoundSet");
        }
    }

    protected void PlaySound(PlayerBase player, string soundSet) {
        if (!player || !GebReelSettings.Sound())
            return;
        EffectSound sound = SEffectManager.PlaySoundOnObject(soundSet, player);
        if (sound)
            sound.SetAutodestroy(true);
    }

    // ---- adrenaline -------------------------------------------------------

    // The rush builds while the tension is in the red and ebbs away once it is
    // out; a snap jolts it (StartFlash). While there is any, a heart beats
    // faster the stronger it is: its sound (with the minigame's sounds on) and
    // a throb of the screen's red edges on each "lub" and "dub".
    protected void UpdateRush(float timeslice, bool inRed, PlayerBase player) {
        if (!GebReelSettings.Adrenaline()) {
            StopRush();
            return;
        }
        if (inRed)
            m_Rush = Math.Min(1, m_Rush + GebReelHudStyle.RUSH_RISE * timeslice);
        else
            m_Rush = Math.Max(0, m_Rush - GebReelHudStyle.RUSH_FALL * timeslice);
        m_Hit = Math.Max(0, m_Hit - GebReelHudStyle.HIT_FALL * timeslice);
        if (m_Rush <= 0 && m_Hit <= 0) {
            StopRush();
            return;
        }

        float period = 60.0 / Math.Lerp(GebReelHudStyle.BPM_CALM, GebReelHudStyle.BPM_RACING, m_Rush);
        if (m_BeatTime < 0 || m_BeatTime >= period) {
            m_BeatTime = 0;
            if (m_Rush > 0)
                PlaySound(player, "geb_Heartbeat_SoundSet");
        }
        float beat = Thump(m_BeatTime) + 0.6 * Thump(m_BeatTime - GebReelHudStyle.DUB_DELAY);
        m_BeatTime += timeslice;

        PPERequester_GebReelAdrenaline requester;
        if (!Class.CastTo(requester, PPERequesterBank.GetRequester(PPERequester_GebReelAdrenaline)))
            return;
        if (!requester.IsRequesterRunning())
            requester.Start();
        m_RushShown = true;
        requester.SetRush(m_Rush, beat, m_Hit);
    }

    // One thump of the heart, t seconds after it starts: a quick swell and fall.
    protected static float Thump(float t) {
        if (t < 0 || t > GebReelHudStyle.BEAT_WIDTH)
            return 0;
        return Math.Sin(t / GebReelHudStyle.BEAT_WIDTH * Math.PI);
    }

    protected void StopRush() {
        m_Rush = 0;
        m_Hit = 0;
        m_BeatTime = -1;
        if (!m_RushShown)
            return;
        m_RushShown = false;
        PPERequester_GebReelAdrenaline requester;
        if (!Class.CastTo(requester, PPERequesterBank.GetRequester(PPERequester_GebReelAdrenaline)))
            return;
        if (requester.IsRequesterRunning())
            requester.Stop();
    }

    // ---- results ----------------------------------------------------------

    // ActionFishingNew.GebFinishFight, on every machine that runs it; only the
    // fishing player's own client shows anything. A landed fight only counts
    // as a catch when vanilla's catch kept the hook (m_FishingResult 1, the
    // same test vanilla uses for its success animation): its hook-loss roll on
    // landing can still lose the fish with the hook.
    static void OnFightResult(FishingActionData fad, int outcome) {
        if (!fad || !fad.m_Player || !fad.m_GebReel)
            return;
        if (g_Game.GetPlayer() != fad.m_Player)
            return;
        bool caught = false;
        if (fad.m_FishingResult == 1)
            caught = true;
        Get().StartFlash(fad.m_GebReel, fad.m_Player, outcome, caught);
    }

    protected void StartFlash(GebReelFight fight, PlayerBase player, int outcome, bool caught) {
        if (!m_InFight)
            BeginFight(fight);
        m_InFight = false;
        m_FlashResult = outcome;
        m_FlashCaught = caught;
        m_FlashTime = 0;
        m_FrozenProgress = fight.m_ShownProgress;
        m_FrozenTension = fight.m_ShownTension;
        m_Running = false;
        if (outcome == GebReelFight.RESULT_LANDED && caught) {
            m_FrozenProgress = 1.0;
            if (m_LastBenchmark * GebReelSettings.Benchmark() < 100)
                PlaySound(player, "geb_ReelClick_SoundSet");
        } else if (outcome == GebReelFight.RESULT_LANDED) {
            player.MessageAction("#str_reel_chat_shook");
        } else if (outcome == GebReelFight.RESULT_SNAPPED) {
            PlaySound(player, "geb_LineSnap_SoundSet");
            player.MessageAction("#str_reel_chat_snapped");
            m_Hit = 1;
            m_Rush = Math.Max(m_Rush, 0.8);
        } else {
            player.MessageAction("#str_reel_chat_escaped");
        }
    }

    // The landed catch's class and weight, from the server (GebReelNet).
    void SetCatch(string type, float kg) {
        m_CatchType = type;
        m_CatchKg = kg;
    }

    // ---- text helpers -----------------------------------------------------

    protected static string DisplayName(string type) {
        if (type == "")
            return "";
        string name = g_Game.ConfigGetTextOut(CFG_VEHICLESPATH + " " + type + " displayName");
        if (name == "")
            return type;
        return name;
    }

    protected static string OneDecimal(float value) {
        int tenths = Math.Round(value * 10);
        int whole = tenths / 10;
        int rest = tenths - whole * 10;
        return whole.ToString() + "." + rest.ToString();
    }

    protected string WeightText(float kg) {
        if (kg <= 0)
            return "";
        if (GebReelSettings.MetricUnits())
            return OneDecimal(kg) + " kg";
        return OneDecimal(kg * 2.20462) + " lb";
    }

    protected static string ZoneWord(int zone) {
        if (zone == 0)
            return Widget.TranslateString("#str_reel_zone_slack");
        if (zone == 2)
            return Widget.TranslateString("#str_reel_zone_snap");
        return Widget.TranslateString("#str_reel_zone_sweet");
    }

    // ---- drawing ----------------------------------------------------------

    protected void Draw(bool fighting) {
        if (g_Game.GetUIManager() && g_Game.GetUIManager().GetMenu()) {
            m_Root.Show(false);
            return;
        }
        m_Root.Show(true);

        int screenW;
        int screenH;
        GetScreenSize(screenW, screenH);
        float s = screenH / 1080.0 * GebReelSettings.HudScale();

        float a = GebReelHudStyle.OPACITY;
        float alpha = a;
        float hintAlpha = 0;
        float flashAlpha = 0;
        if (fighting) {
            hintAlpha = a * Math.Clamp(1.0 - (m_Age - GebReelHudStyle.HINT_SECONDS) / GebReelHudStyle.HINT_FADE, 0, 1);
        } else {
            alpha = a * GebReelHudStyle.RESULT_BARS;
            flashAlpha = a * Math.Clamp((GebReelHudStyle.FLASH_SECONDS - m_FlashTime) / GebReelHudStyle.FLASH_FADE, 0, 1);
        }

        float progress = Math.Clamp(m_FrozenProgress, 0, 1);
        float tension = Math.Clamp(m_FrozenTension, 0, 1);
        bool running = fighting && m_Running;

        // the zone the tension is in; the red pulses
        int zone = 1;
        float pulse = 1.0;
        if (tension >= GebReelTuning.ZONE_RED_START) {
            zone = 2;
            if (fighting)
                pulse = 0.72 + 0.28 * Math.Sin(m_Clock * Math.PI2 * GebReelHudStyle.PULSE_HZ);
        } else if (tension < GebReelTuning.ZONE_LOW_END) {
            zone = 0;
        }

        float mutedAlpha = alpha * GebReelHudStyle.MUTED_ALPHA;
        float barW = GebReelHudStyle.BAR_W * s;
        float xL = (screenW - barW) / 2;
        float xR = xL + barW;
        float rowH = GebReelHudStyle.ROW * s;
        float yBottom = screenH - GebReelHudStyle.BOTTOM * s;
        float stack = (GebReelHudStyle.ROW + GebReelHudStyle.ROW_GAP + GebReelHudStyle.REEL_H + GebReelHudStyle.BARS_GAP + GebReelHudStyle.ROW + GebReelHudStyle.ROW_GAP + GebReelHudStyle.TENS_H) * s;
        float y = yBottom - stack;

        // reel: the label (or the run warning) and the percentage on one
        // baseline, the bar under them
        float valuePx = GebReelHudStyle.VALUE_PX * s;
        float labelPx = GebReelHudStyle.LABEL_PX * s;
        float valueTop = y + (rowH - valuePx / GebReelHudStyle.TEXT_PROPORTION) / 2;
        float labelTop = BaselineTop(valueTop, valuePx, labelPx);
        int pct = Math.Floor(progress * 100.0);
        if (running)
            PlaceText(m_TextReel, 0, xL, labelTop, labelPx, barW * 0.8, Widget.TranslateString("#str_reel_run"), GebReelColors.Run(), alpha);
        else
            PlaceText(m_TextReel, 0, xL, labelTop, labelPx, barW * 0.8, Widget.TranslateString("#str_reel_label_reel"), GebReelColors.Muted(), mutedAlpha);
        PlaceText(m_TextReelValue, 2, xR, valueTop, valuePx, 200 * s, pct.ToString() + "%", GebReelColors.Text(), alpha);
        y += (GebReelHudStyle.ROW + GebReelHudStyle.ROW_GAP) * s;
        int fillColor = GebReelColors.Reel();
        if (running)
            fillColor = GebReelColors.Run();
        PlaceReelBar(xL, y, barW, GebReelHudStyle.REEL_H * s, progress, fillColor, alpha, s);
        y += (GebReelHudStyle.REEL_H + GebReelHudStyle.BARS_GAP) * s;

        // tension: the label and the zone's word, the gauge under them
        float statusPx = GebReelHudStyle.STATUS_PX * s;
        float statusTop = y + (rowH - statusPx / GebReelHudStyle.TEXT_PROPORTION) / 2;
        PlaceText(m_TextTension, 0, xL, BaselineTop(statusTop, statusPx, labelPx), labelPx, barW * 0.6, Widget.TranslateString("#str_reel_label_tension"), GebReelColors.Muted(), mutedAlpha);
        PlaceText(m_TextTensionValue, 2, xR, statusTop, statusPx, barW * 0.6, ZoneWord(zone), GebReelColors.Zone(zone), alpha * pulse);
        y += (GebReelHudStyle.ROW + GebReelHudStyle.ROW_GAP) * s;
        PlaceTension(xL, y, barW, GebReelHudStyle.TENS_H * s, tension, zone, alpha, pulse, s);

        DrawHint(screenW / 2.0, yBottom + GebReelHudStyle.HINT_GAP * s, s, hintAlpha);
        DrawFlash(screenW, screenH, s, flashAlpha);
    }

    // The reel bar: its dark track, the fill from the left and a dark notch
    // at each benchmark.
    protected void PlaceReelBar(float x, float y, float width, float height, float progress, int color, float alpha, float s) {
        m_ReelTrack.Place(x, y, width, height, ARGB(255, 0, 0, 0), alpha * GebReelHudStyle.TRACK_ALPHA);
        m_ReelFill.Place(x, y, width * progress, height, color, alpha);
        float notchW = Math.Max(1, Math.Round(GebReelHudStyle.NOTCH * s));
        int step = GebReelSettings.Benchmark();
        int notch = 0;
        for (int b = step; b < 100 && notch < GebReelHudStyle.MAX_NOTCHES; b += step) {
            GebReelWidgets.PlaceRect(m_Notches[notch], x + width * b / 100.0 - notchW / 2, y, notchW, height, ARGB(255, 0, 0, 0), alpha * GebReelHudStyle.NOTCH_ALPHA);
            notch++;
        }
        for (; notch < GebReelHudStyle.MAX_NOTCHES; notch++)
            m_Notches[notch].Show(false);
    }

    // The tension gauge: each zone a segment on its own dark track, the one
    // the tension is in lit, the others dim, and the white fish at the
    // tension, outlined by four dark copies of itself. (x, y) is the bar's top
    // left.
    protected void PlaceTension(float x, float y, float length, float thick, float tension, int zone, float alpha, float pulse, float s) {
        float gap = GebReelHudStyle.BAND_GAP * s;
        for (int z = 0; z < 3; z++) {
            float from = 0;
            float to = GebReelTuning.ZONE_LOW_END;
            if (z == 1) {
                from = GebReelTuning.ZONE_LOW_END;
                to = GebReelTuning.ZONE_RED_START;
            } else if (z == 2) {
                from = GebReelTuning.ZONE_RED_START;
                to = 1;
            }
            float start = length * from;
            float end = length * to;
            if (z > 0)
                start += gap / 2;
            if (z < 2)
                end -= gap / 2;
            float bandAlpha = GebReelHudStyle.BAND_DIM;
            if (z == zone) {
                bandAlpha = GebReelHudStyle.BAND_LIT;
                if (z == 2)
                    bandAlpha = bandAlpha * pulse;
            }
            m_ZoneTracks[z].Place(x + start, y, end - start, thick, ARGB(255, 0, 0, 0), alpha * GebReelHudStyle.TRACK_ALPHA);
            m_ZoneFills[z].Place(x + start, y, end - start, thick, GebReelColors.Zone(z), alpha * bandAlpha);
        }

        float cell = GebReelHudStyle.FISH * s;
        float body = cell * GebReelHudStyle.FISH_BODY;
        float edge = GebReelHudStyle.FISH_OUTLINE * s;
        float cx = x + Math.Clamp(length * tension, body / 2, length - body / 2);
        float cy = y + thick / 2;
        for (int k = 0; k < 4; k++) {
            float dx = 0;
            float dy = 0;
            if (k == 0)
                dx = edge;
            else if (k == 1)
                dx = -edge;
            else if (k == 2)
                dy = edge;
            else
                dy = -edge;
            GebReelWidgets.PlaceRect(m_FishOutline[k], cx - cell / 2 + dx, cy - cell / 2 + dy, cell, cell, ARGB(255, 0, 0, 0), alpha * GebReelHudStyle.FISH_OUTLINE_ALPHA);
        }
        GebReelWidgets.PlaceRect(m_Fish, cx - cell / 2, cy - cell / 2, cell, cell, ARGB(255, 255, 255, 255), alpha);
    }

    // The hint, one row centred under the bars: [icon] hold to reel, [icon]
    // release to ease off. The words are measured, so translations of any
    // length stay centred.
    protected void DrawHint(float centreX, float top, float s, float alpha) {
        if (alpha <= 0) {
            m_IconHold.Show(false);
            m_IconHoldShadow.Show(false);
            m_IconRelease.Show(false);
            m_IconReleaseShadow.Show(false);
            m_TextHold.Show(false);
            m_TextRelease.Show(false);
            return;
        }
        string holdLine = Widget.TranslateString("#str_reel_hint_hold");
        string releaseLine = Widget.TranslateString("#str_reel_hint_release");
        float hintPx = GebReelHudStyle.HINT_PX * s;
        float iconSize = GebReelHudStyle.MOUSE_ICON * s;
        float shadow = GebReelHudStyle.ICON_SHADOW * s;
        float shadowAlpha = alpha * GebReelHudStyle.ICON_SHADOW_ALPHA;
        float rowH = Math.Max(iconSize, hintPx / GebReelHudStyle.TEXT_PROPORTION);
        float midY = top + rowH / 2;
        float hintTop = midY - hintPx / GebReelHudStyle.TEXT_PROPORTION / 2;
        float iconTop = midY - iconSize / 2;
        int white = GebReelColors.Text();
        int black = ARGB(255, 0, 0, 0);

        // set the words first, to measure them
        PlaceText(m_TextHold, 0, 0, hintTop, hintPx, 600 * s, holdLine, white, alpha);
        PlaceText(m_TextRelease, 0, 0, hintTop, hintPx, 600 * s, releaseLine, white, alpha);
        float holdW = TextWidth(m_TextHold, holdLine, hintPx);
        float releaseW = TextWidth(m_TextRelease, releaseLine, hintPx);
        float iconGap = GebReelHudStyle.HINT_ICON_GAP * s;
        float total = iconSize + iconGap + holdW + GebReelHudStyle.HINT_GROUP_GAP * s + iconSize + iconGap + releaseW;

        float x = centreX - total / 2;
        GebReelWidgets.PlaceRect(m_IconHoldShadow, x, iconTop + shadow, iconSize, iconSize, black, shadowAlpha);
        GebReelWidgets.PlaceRect(m_IconHold, x, iconTop, iconSize, iconSize, white, alpha);
        x += iconSize + iconGap;
        m_TextHold.SetPos(x, hintTop);
        x += holdW + GebReelHudStyle.HINT_GROUP_GAP * s;
        GebReelWidgets.PlaceRect(m_IconReleaseShadow, x, iconTop + shadow, iconSize, iconSize, black, shadowAlpha);
        GebReelWidgets.PlaceRect(m_IconRelease, x, iconTop, iconSize, iconSize, white, alpha);
        x += iconSize + iconGap;
        m_TextRelease.SetPos(x, hintTop);
    }

    // The centred result line above the middle of the screen: the title, a
    // short rule in its colour, and what happened.
    protected void DrawFlash(int screenW, int screenH, float s, float alpha) {
        if (alpha <= 0) {
            m_TextFlash.Show(false);
            m_TextFlashSub.Show(false);
            m_FlashRule.Hide();
            return;
        }
        int white = GebReelColors.Text();
        string title = Widget.TranslateString("#str_reel_flash_escaped");
        string sub = Widget.TranslateString("#str_reel_flash_escaped_sub");
        int titleColor = white;
        int ruleColor = ARGB(255, 255, 255, 255);
        float ruleAlpha = alpha * GebReelHudStyle.FLASH_RULE_ALPHA;
        if (m_FlashResult == GebReelFight.RESULT_LANDED && !m_FlashCaught) {
            title = Widget.TranslateString("#str_reel_flash_shook");
            sub = Widget.TranslateString("#str_reel_flash_shook_sub");
        } else if (m_FlashResult == GebReelFight.RESULT_LANDED) {
            title = Widget.TranslateString("#str_reel_flash_landed");
            string landedType = m_CatchType;
            if (landedType == "")
                landedType = m_FightType;
            sub = DisplayName(landedType);
            string weight = WeightText(m_CatchKg);
            if (weight != "")
                sub = sub + "  ·  " + weight;
            ruleColor = GebReelColors.Zone(1);
            ruleAlpha = alpha;
        } else if (m_FlashResult == GebReelFight.RESULT_SNAPPED) {
            title = Widget.TranslateString("#str_reel_flash_snapped");
            sub = Widget.TranslateString("#str_reel_flash_snapped_sub");
            titleColor = GebReelColors.Zone(2);
            ruleColor = GebReelColors.Zone(2);
            ruleAlpha = alpha;
        }
        float centreX = screenW / 2.0;
        float top = screenH / 2.0 - GebReelHudStyle.FLASH_Y * s;
        float ruleY = top + (GebReelHudStyle.FLASH_PX / GebReelHudStyle.TEXT_PROPORTION + 4) * s;
        float ruleW = GebReelHudStyle.FLASH_RULE_W * s;
        PlaceText(m_TextFlash, 1, centreX, top, GebReelHudStyle.FLASH_PX * s, 1600 * s, title, titleColor, alpha);
        m_FlashRule.Place(centreX - ruleW / 2, ruleY, ruleW, GebReelHudStyle.FLASH_RULE_H * s, ruleColor, ruleAlpha);
        PlaceText(m_TextFlashSub, 1, centreX, ruleY + 14 * s, GebReelHudStyle.FLASH_SUB_PX * s, 1600 * s, sub, white, alpha * 0.92);
    }
}
