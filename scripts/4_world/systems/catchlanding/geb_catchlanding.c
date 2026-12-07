/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// Fresh catches (general.json CatchLandingSettings). A fish landed with a rod
// flies out of the water to the angler's feet, wriggling as it comes, and then
// flops about there, weaker and weaker, until it lies still for good.
//
//  - The server spawns the catch where vanilla does (TrySpawnCatch, at the
//    angler's feet, geb_actionfishingnew.c) and marks it a fresh catch
//    (Edible_Base.GebStartLanding, geb_freshcatch.c): a synced state and where
//    it left the water.
//  - Every client that gets the fish while it is still flying in hides it and
//    flies a local copy of it from the water to it (GebCatchFlights below),
//    with vanilla's fishing splash where it leaves the water; over the last
//    stretch the copy turns to lie exactly as the real fish lies, and then the
//    real one shows again. A client that only gets the fish later sees it
//    where it lies.
//  - After the flight the server makes it flop: small physical hops and flips
//    (vanilla's ThrowPhysically, then an impulse and a spin), weaker and less
//    often, for about CatchFlopTime seconds. Picked up, moved, deleted or in
//    the water, it stops, and nothing ever starts it again (the state only
//    moves forward, and a restart forgets it).
//
// Only whole fish fly and flop (GebCatchLanding.Flops); junk, lobsters, crabs
// and squid land as before. Nothing here plays a player animation.

class GebCatchLanding {
    // Edible_Base.m_GebLanding
    const int NONE = 0;
    const int FLYING = 1;
    const int FLOPPING = 2;
    const int DONE = 3;

    const float MAX_FROM = 60;          // m: the flight starts at most this far away (the synced offset holds 64)
    const float MIN_FLIGHT = 1.0;       // m: nearer than this, no flight
    const float FLOP_DELAY = 0.3;       // s after the flight before the first flop (a client starts its flight a moment late)
    const float SMALL_KG = 0.5;         // SizeOf: 0 at this full weight or lighter ...
    const float BIG_KG = 60;            // ... 1 at this or heavier (log scale)

    static GebCatchLandingConf Conf() {
        if (!m_gebsConfig || !m_gebsConfig.General)
            return null;
        return m_gebsConfig.General.CatchLandingSettings;
    }

    static bool FlightEnabled() {
        GebCatchLandingConf conf = Conf();
        if (!conf)
            return true;
        return conf.CatchFlightEnable;
    }

    static bool FlopEnabled() {
        GebCatchLandingConf conf = Conf();
        if (!conf)
            return true;
        return conf.CatchFlopEnable;
    }

    static float FlopTime() {
        GebCatchLandingConf conf = Conf();
        if (!conf || conf.CatchFlopTime <= 0)
            return 60;
        return Math.Clamp(conf.CatchFlopTime, 5, 300);
    }

    // Whole fish, as a water barrel's live catches (geb_ediblebase.c), but not
    // lobsters, crabs or squid (they are trap catches, but a server can make
    // them rod catches, and they share the salt-water fish's base).
    static bool Flops(EntityAI item) {
        if (!item)
            return false;
        if (item.IsKindOf("geb_Lobster_Base") || item.IsKindOf("geb_Squid_Base") || item.IsKindOf("geb_KingCrab") || item.IsKindOf("geb_SnowCrab"))
            return false;
        if (item.IsKindOf("geb_FreshFish_Base") || item.IsKindOf("geb_SaltFish_Base") || item.IsKindOf("geb_LargeFish_Base") || item.IsKindOf("geb_FatHeadMinnow"))
            return true;
        return item.IsKindOf("Carp") || item.IsKindOf("Mackerel") || item.IsKindOf("WalleyePollock") || item.IsKindOf("SteelheadTrout") || item.IsKindOf("Catfish") || item.IsKindOf("Sardines") || item.IsKindOf("Bitterlings");
    }

    // 0 for a small fish .. 1 for a big one, from its full weight.
    static float SizeOf(string type) {
        float kg = GebReelFight.FullWeightKg(type);
        if (kg <= 0)
            return 0.3;
        float lowest = Math.Log2(GebCatchLanding.SMALL_KG);
        float highest = Math.Log2(GebCatchLanding.BIG_KG);
        return Math.Clamp((Math.Log2(kg) - lowest) / (highest - lowest), 0, 1);
    }

    // Seconds a flight over this many metres takes.
    static float FlightTime(float distance) {
        return Math.Clamp(0.45 + 0.03 * distance, 0.5, 1.2);
    }

    // Server (and offline): the rod's catch has just spawned at the angler's
    // feet. It leaves the water where the line was cast.
    static void OnCaught(EntityAI caught, FishingActionData fad) {
        Edible_Base fish = Edible_Base.Cast(caught);
        if (!fish || !fish.GebCanLand() || !fad || !fad.m_Target)
            return;
        if (!FlightEnabled() && !FlopEnabled())
            return;
        vector from = fad.m_Target.GetCursorHitPos();
        float depth = g_Game.GetWaterDepth(from);
        from[1] = from[1] + Math.Max(depth, 0);
        fish.GebStartLanding(from);
    }

    // The model's own head, back and side directions for a fish, from how it
    // hangs on the fish mounts (GebMountPoses, written by
    // tools/build_mount_poses.py): the mount turns the fish so its head points
    // to the board's -X, its back up and its good side out, after a proxy that
    // lays its +X up and its +Y along -X. Undoing those turns on the board's
    // axes gives the model's (checked against the tool's own frames for every
    // species). A fish without a pose flies as its model lies: +Z ahead, +Y up.
    static void ModelAxes(string type, out vector head, out vector back, out vector side) {
        GebMountPose pose = GebMountPoses.Get(type);
        if (!pose) {
            head = "0 0 1";
            back = "0 1 0";
            side = "1 0 0";
            return;
        }
        head = -UndoPose(pose, "1 0 0");
        back = UndoPose(pose, "0 1 0");
        side = UndoPose(pose, "0 0 1");
    }

    // A board axis back in the model's coordinates: Base^T Rz(-roll) Rx(-pitch)
    // Ry(-yaw), with the tool's rotation matrices.
    protected static vector UndoPose(GebMountPose pose, vector axis) {
        vector v = Turn(axis, 1, -pose.Yaw);
        v = Turn(v, 0, -pose.Pitch);
        v = Turn(v, 2, -pose.Roll);
        return Vector(v[1], -v[0], v[2]);
    }

    // v turned by deg about the X (0), Y (1) or Z (2) axis, as
    // build_mount_poses.rot does it.
    protected static vector Turn(vector v, int axis, float deg) {
        float c = Math.Cos(deg * Math.DEG2RAD);
        float s = Math.Sin(deg * Math.DEG2RAD);
        // whole multiples of 90 degrees: keep the zeros exact
        c = Math.Round(c * 1000000) / 1000000;
        s = Math.Round(s * 1000000) / 1000000;
        if (axis == 0)
            return Vector(v[0], c * v[1] - s * v[2], s * v[1] + c * v[2]);
        if (axis == 1)
            return Vector(c * v[0] + s * v[2], v[1], -s * v[0] + c * v[2]);
        return Vector(c * v[0] - s * v[1], s * v[0] + c * v[1], v[2]);
    }

    static vector Cross(vector a, vector b) {
        return Vector(a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]);
    }
}

// One flight, on a client (or offline): a local copy of the fish from the
// water to where the real one lies hidden.
class GebCatchFlight {
    const float WIGGLE_DEG_SMALL = 28;  // tail beat: how far the body swings (a small fish) ...
    const float WIGGLE_DEG_BIG = 14;    // ... and a big one
    const float WIGGLE_HZ_SMALL = 7;    // beats per second, small ...
    const float WIGGLE_HZ_BIG = 3;      // ... and big
    const float ROLL_DEG = 16;          // a slow twist about its length
    const float ROLL_HZ = 1.7;
    const float SETTLE_FROM = 0.6;      // from this far along it turns to lie as the real fish lies

    EntityAI m_Fish;
    Object m_Copy;
    vector m_From;
    vector m_To;
    float m_Time;
    float m_Age;
    float m_Arc;
    float m_WiggleDeg;
    float m_WiggleHz;
    float m_Handed;                     // +1 or -1: which way round the model's head, back and side go
    vector m_Head;                      // the fish's head, back and side in its model
    vector m_Back;
    vector m_Side;
    vector m_Rest[3];                   // the real fish's turn where it lies

    void GebCatchFlight(EntityAI fish, Object copy, vector from) {
        m_Fish = fish;
        m_Copy = copy;
        m_From = from;
        m_To = fish.GetPosition();
        vector travel = m_To - m_From;
        float distance = travel.Length();
        m_Time = GebCatchLanding.FlightTime(distance);
        m_Arc = Math.Clamp(1.0 + 0.12 * distance, 1.2, 3.5);
        float size = GebCatchLanding.SizeOf(fish.GetType());
        m_WiggleDeg = Math.Lerp(WIGGLE_DEG_SMALL, WIGGLE_DEG_BIG, size);
        m_WiggleHz = Math.Lerp(WIGGLE_HZ_SMALL, WIGGLE_HZ_BIG, size);
        vector modelHead;
        vector modelBack;
        vector modelSide;
        GebCatchLanding.ModelAxes(fish.GetType(), modelHead, modelBack, modelSide);
        m_Head = modelHead;
        m_Back = modelBack;
        m_Side = modelSide;
        m_Handed = 1;
        if (vector.Dot(m_Side, GebCatchLanding.Cross(m_Head, m_Back)) < 0)
            m_Handed = -1;
        vector restMat[4];
        fish.GetTransform(restMat);
        m_Rest[0] = restMat[0];
        m_Rest[1] = restMat[1];
        m_Rest[2] = restMat[2];
    }

    // false once it is over: landed, or the real fish was picked up, moved or
    // deleted on the way.
    bool Update(float timeslice) {
        m_Age += timeslice;
        if (!m_Copy || !m_Fish || m_Fish.IsSetForDeletion() || m_Fish.GetHierarchyParent())
            return false;
        Edible_Base fish = Edible_Base.Cast(m_Fish);
        if (fish && fish.m_GebLanding == GebCatchLanding.DONE)
            return false;
        if (m_Age >= m_Time)
            return false;
        Place();
        return true;
    }

    // Along a high arc, head first, the body swinging as its tail beats; from
    // SETTLE_FROM on it turns to lie as the real fish does.
    void Place() {
        float u = Math.Clamp(m_Age / m_Time, 0, 1);
        vector travel = m_To - m_From;
        vector pos = m_From + travel * u;
        float lift = m_Arc * 4 * u * (1 - u);
        pos[1] = pos[1] + lift;

        vector heading = travel;
        float climb = m_Arc * 4 * (1 - 2 * u);
        heading[1] = heading[1] + climb;
        heading.Normalize();
        vector up = vector.Up;
        vector back = up - heading * vector.Dot(up, heading);
        if (back.Length() < 0.01)
            back = vector.Forward;
        back.Normalize();
        vector side = GebCatchLanding.Cross(heading, back) * m_Handed;

        float settle = Math.Clamp((u - SETTLE_FROM) / (1 - SETTLE_FROM), 0, 1);
        settle = settle * settle * (3 - 2 * settle);
        float beat = m_WiggleDeg * (1 - settle) * Math.DEG2RAD * Math.Sin(m_Age * m_WiggleHz * Math.PI2);
        float cosBeat = Math.Cos(beat);
        float sinBeat = Math.Sin(beat);
        vector head = heading * cosBeat + side * sinBeat;
        side = side * cosBeat - heading * sinBeat;
        float twist = ROLL_DEG * (1 - settle) * Math.DEG2RAD * Math.Sin(m_Age * ROLL_HZ * Math.PI2);
        float cosTwist = Math.Cos(twist);
        float sinTwist = Math.Sin(twist);
        vector backNow = back * cosTwist + side * sinTwist;
        side = side * cosTwist - back * sinTwist;

        vector turn[3];
        turn[0] = head * m_Head[0] + backNow * m_Back[0] + side * m_Side[0];
        turn[1] = head * m_Head[1] + backNow * m_Back[1] + side * m_Side[1];
        turn[2] = head * m_Head[2] + backNow * m_Back[2] + side * m_Side[2];
        if (settle > 0) {
            float flying[4];
            float resting[4];
            float now[4];
            Math3D.MatrixToQuat(turn, flying);
            Math3D.MatrixToQuat(m_Rest, resting);
            Math3D.QuatLerp(now, flying, resting, settle);
            Math3D.QuatToMatrix(now, turn);
        }

        vector mat[4];
        mat[0] = turn[0];
        mat[1] = turn[1];
        mat[2] = turn[2];
        mat[3] = pos;
        m_Copy.SetTransform(mat);
    }

    // The copy goes and the real fish shows again.
    void Finish() {
        if (m_Copy)
            g_Game.ObjectDelete(m_Copy);
        m_Copy = null;
        if (m_Fish && !m_Fish.IsSetForDeletion())
            m_Fish.SetInvisible(false);
    }
}

// The flights on this machine (client or offline), stepped every frame while
// there are any. Managed, like the reel HUD (it inserts its Tick in the GUI
// update queue); the mission destroys it (geb_missionbase.c).
class GebCatchFlights: Managed {
    protected static ref GebCatchFlights s_Instance;
    protected ref array<ref GebCatchFlight> m_Flights = new array<ref GebCatchFlight>();
    protected bool m_Ticking;

    static void Start(EntityAI fish, vector from) {
        if (!fish || g_Game.IsDedicatedServer())
            return;
        if (!s_Instance)
            s_Instance = new GebCatchFlights();
        s_Instance.Add(fish, from);
    }

    static void Destroy() {
        s_Instance = null;
    }

    void ~GebCatchFlights() {
        foreach (GebCatchFlight flight : m_Flights)
            flight.Finish();
        m_Flights.Clear();
        if (m_Ticking && g_Game && g_Game.GetUpdateQueue(CALL_CATEGORY_GUI))
            g_Game.GetUpdateQueue(CALL_CATEGORY_GUI).Remove(Tick);
    }

    void Add(EntityAI fish, vector from) {
        vector travel = fish.GetPosition() - from;
        if (travel.Length() < GebCatchLanding.MIN_FLIGHT)
            return;
        Object copy = g_Game.CreateObjectEx(fish.GetType(), from, ECE_LOCAL | ECE_KEEPHEIGHT | ECE_NOSURFACEALIGN);
        if (!copy)
            return;
        GebCatchFlight flight = new GebCatchFlight(fish, copy, from);
        fish.SetInvisible(true);
        flight.Place();
        m_Flights.Insert(flight);

        // vanilla's fishing splash where it leaves the water
        string splash = "Fishing_splash_small_SoundSet";
        if (GebCatchLanding.SizeOf(fish.GetType()) > 0.35)
            splash = "Fishing_splash_SoundSet";
        EffectSound sound = SEffectManager.PlaySound(splash, from);
        if (sound)
            sound.SetAutodestroy(true);
        ParticleManager.GetInstance().PlayInWorld(ParticleList.FISHING_SIGNAL_SPLASH, from);

        if (!m_Ticking) {
            g_Game.GetUpdateQueue(CALL_CATEGORY_GUI).Insert(Tick);
            m_Ticking = true;
        }
    }

    void Tick(float timeslice) {
        for (int i = m_Flights.Count() - 1; i >= 0; i--) {
            GebCatchFlight flight = m_Flights[i];
            if (!flight.Update(timeslice)) {
                flight.Finish();
                m_Flights.Remove(i);
            }
        }
        if (m_Flights.Count() == 0 && m_Ticking) {
            g_Game.GetUpdateQueue(CALL_CATEGORY_GUI).Remove(Tick);
            m_Ticking = false;
        }
    }
}
