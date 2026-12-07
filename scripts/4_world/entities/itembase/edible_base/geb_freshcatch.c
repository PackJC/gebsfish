/*

  CREATED BY PACKJC
  https://github.com/PackJC/gebsfish
  https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
  https://discord.com/invite/G8uSGZ8yyf
  Contributions welcome via github

*/

// A fresh catch (scripts/4_world/systems/catchlanding/geb_catchlanding.c):
// a whole fish just landed with a rod flies in from the water (each client
// draws that) and then flops on the ground (the server does that) until it
// lies still for good. Only fish that can flop (GebCatchLanding.Flops) carry
// the synced state; every other food item is untouched.
modded class Edible_Base {
    // A hop's landing is looked for this far out (m), a little past the
    // longest hop, and this far below the fish (a drop deeper than that, off
    // a pier or a quay, counts as no landing).
    static const float GEB_HOP_REACH = 0.6;
    static const float GEB_HOP_DROP = 1.0;
    // Ways round tried before a fish hops on the spot.
    static const int GEB_HOP_TRIES = 8;

    // GebCatchLanding.NONE / FLYING / FLOPPING / DONE. Only ever moves forward,
    // and isn't saved: after a restart a fish is just a fish.
    int m_GebLanding;
    // Where it left the water, from where it lies (metres), for the flight.
    float m_GebFromX;
    float m_GebFromY;
    float m_GebFromZ;
    protected bool m_GebCanLand;        // a fish that flops: the state above is synced
    protected bool m_GebFlightShown;    // client: its flight has been started
    protected float m_GebFlopAge;       // server: seconds of flopping so far
    protected float m_GebFlopTime;      // server: how long this one flops

    void Edible_Base() {
        if (!GebCatchLanding.Flops(this))
            return;
        m_GebCanLand = true;
        RegisterNetSyncVariableInt("m_GebLanding", 0, 3);
        RegisterNetSyncVariableFloat("m_GebFromX", -64, 64, 2);
        RegisterNetSyncVariableFloat("m_GebFromY", -64, 64, 2);
        RegisterNetSyncVariableFloat("m_GebFromZ", -64, 64, 2);
    }

    bool GebCanLand() {
        return m_GebCanLand;
    }

    // Server (and offline), right after the rod's catch spawned: it left the
    // water at `from`. With the flight on it flies in first (clients draw it,
    // FlightTime long), then it flops; the server waits that long, plus a
    // moment for a client that starts its flight late, before the first flop.
    void GebStartLanding(vector from) {
        if (!m_GebCanLand || m_GebLanding != GebCatchLanding.NONE)
            return;
        vector offset = from - GetPosition();
        float distance = offset.Length();
        if (distance > GebCatchLanding.MAX_FROM) {
            offset = offset * (GebCatchLanding.MAX_FROM / distance);
            distance = GebCatchLanding.MAX_FROM;
        }
        m_GebFromX = offset[0];
        m_GebFromY = offset[1];
        m_GebFromZ = offset[2];

        float wait = GebCatchLanding.FLOP_DELAY;
        if (GebCatchLanding.FlightEnabled() && distance >= GebCatchLanding.MIN_FLIGHT) {
            m_GebLanding = GebCatchLanding.FLYING;
            wait += GebCatchLanding.FlightTime(distance);
        } else {
            m_GebLanding = GebCatchLanding.FLOPPING;
        }
        SetSynchDirty();
        if (!g_Game.IsMultiplayer())
            GebMaybeFly();

        if (GebCatchLanding.FlopEnabled()) {
            m_GebFlopTime = GebCatchLanding.FlopTime() * Math.RandomFloat(0.85, 1.15);
            m_GebFlopAge = 0;
            g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(GebFlopStep, wait * 1000, false);
        } else {
            g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(GebEndLanding, wait * 1000, false);
        }
    }

    // Client (and offline): a fish still flying in when this machine gets it
    // flies from the water; one that is already down just lies there.
    protected void GebMaybeFly() {
        if (!m_GebCanLand || m_GebFlightShown || m_GebLanding != GebCatchLanding.FLYING || g_Game.IsDedicatedServer())
            return;
        m_GebFlightShown = true;
        GebCatchFlights.Start(this, GetPosition() + Vector(m_GebFromX, m_GebFromY, m_GebFromZ));
    }

    // Server: one flop, then the next, further apart as it tires. Ends when
    // its time is up or it is no longer lying loose on dry ground.
    protected void GebFlopStep() {
        if (m_GebLanding == GebCatchLanding.DONE || IsSetForDeletion())
            return;
        if (!GebLyingLoose()) {
            GebEndLanding();
            return;
        }
        if (m_GebLanding != GebCatchLanding.FLOPPING) {
            m_GebLanding = GebCatchLanding.FLOPPING;
            SetSynchDirty();
        }
        float vigor = 1 - m_GebFlopAge / m_GebFlopTime;
        if (vigor <= 0) {
            GebEndLanding();
            return;
        }
        GebFlop(vigor);
        float wait = Math.Lerp(0.45, 2.8, 1 - vigor) * Math.RandomFloat(0.7, 1.3);
        m_GebFlopAge += wait;
        g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(GebFlopStep, wait * 1000, false);
    }

    // On the ground, not in anything, and not in the water.
    protected bool GebLyingLoose() {
        if (GetHierarchyParent())
            return false;
        InventoryLocation location = new InventoryLocation();
        if (!GetInventory() || !GetInventory().GetCurrentInventoryLocation(location) || location.GetType() != InventoryLocationType.GROUND)
            return false;
        return g_Game.GetWaterDepth(GetPosition()) < 0.1;
    }

    // A hop and a flip: vanilla makes it a physical item again
    // (ThrowPhysically, as when it is dropped), then it is pushed up and a
    // little aside, mostly away from the water it came from, and spun about a
    // random level axis with a tail slap about the vertical. Small fish hop
    // higher and spin faster; vigor 1 .. 0 weakens it all as it tires.
    protected void GebFlop(float vigor) {
        ThrowPhysically(null, vector.Zero, false);
        if (!dBodyIsDynamic(this)) {
            // still static: make the body dynamic directly, not colliding
            // with characters (as ThrowPhysically's last argument asks)
            CreateDynamicPhysics(PhxInteractionLayers.DYNAMICITEM_NOCHAR);
            EnableDynamicCCD(true);
            SetDynamicPhysicsLifeTime(4.0);
        }
        if (!dBodyIsDynamic(this))
            return;
        float mass = dBodyGetMass(this);
        if (mass <= 0)
            return;
        float size = GebCatchLanding.SizeOf(GetType());
        float strength = 0.35 + 0.65 * vigor;

        float rise = Math.Lerp(2.1, 0.8, size) * strength * Math.RandomFloat(0.8, 1.2);
        float drift = Math.Lerp(0.7, 0.25, size) * strength * Math.RandomFloat(0.5, 1.0);
        vector push = GebHopAside() * drift;
        push[1] = rise;
        dBodyApplyImpulse(this, push * mass);

        vector inertia = dBodyGetLocalInertia(this);
        float spinInertia = (inertia[0] + inertia[1] + inertia[2]) / 3;
        if (spinInertia <= 0)
            return;
        float spin = Math.Lerp(10, 3, size) * strength;
        float spinAngle = Math.RandomFloat(0, Math.PI2);
        vector spinAxis = Vector(Math.Cos(spinAngle), Math.RandomFloat(-0.5, 0.5), Math.Sin(spinAngle));
        dBodyApplyTorqueImpulse(this, spinAxis * (spin * spinInertia));
    }

    // Which way a hop goes (level, unit length): a random way, mostly away from
    // the water it came from, and only one where it lands on something. On a
    // pier, a boat or a quay over deep water a hop the wrong way would drop it
    // into the water, out of reach, so there it tries the other ways round; with
    // none safe it hops on the spot.
    protected vector GebHopAside() {
        vector away = Vector(-m_GebFromX, 0, -m_GebFromZ);
        if (away.Length() > 0.01)
            away.Normalize();
        float angle = Math.RandomFloat(0, Math.PI2);
        for (int tries = 0; tries < GEB_HOP_TRIES; tries++) {
            float turn = angle + tries * Math.PI2 / GEB_HOP_TRIES;
            vector aside = Vector(Math.Cos(turn), 0, Math.Sin(turn)) + away * 0.6;
            if (aside.Length() <= 0.01)
                continue;
            aside.Normalize();
            if (GebLandsOnSomething(aside))
                return aside;
        }
        return vector.Zero;
    }

    // True when straight down from a hop's length that way there is ground or
    // something to lie on above the water, not the water or a drop past it.
    protected bool GebLandsOnSomething(vector aside) {
        vector over = GetPosition() + aside * GEB_HOP_REACH + Vector(0, 1.0, 0);
        vector under = over - Vector(0, GEB_HOP_DROP + 1.0, 0);
        vector hit;
        vector normal;
        int component;
        if (!DayZPhysics.RaycastRV(over, under, hit, normal, component, null, null, this, false, false, ObjIntersectGeom))
            return false;
        return g_Game.GetWaterDepth(hit) < 0.1;
    }

    // Done for good: it lies still, and nothing starts it again.
    protected void GebEndLanding() {
        g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(GebFlopStep);
        g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(GebEndLanding);
        if (m_GebLanding == GebCatchLanding.DONE)
            return;
        m_GebLanding = GebCatchLanding.DONE;
        SetSynchDirty();
    }

    override void EEInit() {
        super.EEInit();
        // A client may have the synced state before this, or only after
        // (OnVariablesSynchronized); look again next frame either way.
        if (m_GebCanLand && !g_Game.IsDedicatedServer() && g_Game.IsMultiplayer())
            g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(GebMaybeFly, 1, false);
    }

    override void OnVariablesSynchronized() {
        super.OnVariablesSynchronized();
        GebMaybeFly();
    }

    // Picked up, put in something or moved off the ground: done for good.
    override void EEItemLocationChanged(notnull InventoryLocation oldLoc, notnull InventoryLocation newLoc) {
        super.EEItemLocationChanged(oldLoc, newLoc);
        if (!m_GebCanLand || !g_Game.IsServer() || newLoc.GetType() == InventoryLocationType.GROUND)
            return;
        if (m_GebLanding == GebCatchLanding.FLYING || m_GebLanding == GebCatchLanding.FLOPPING)
            GebEndLanding();
    }

    override void EEDelete(EntityAI parent) {
        if (m_GebCanLand) {
            g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(GebFlopStep);
            g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(GebEndLanding);
            g_Game.GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(GebMaybeFly);
        }
        super.EEDelete(parent);
    }
}
