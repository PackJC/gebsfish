// Per-cast state the mod adds to vanilla's fishing action data.
modded class FishingActionData {
    // World inputs for this cast's catch math, identical on client and server
    // (see GebFishingSnapshot).
    ref GebFishingSnapshot m_GebSnapshot;
    // Set on the server when the reel-in actually spawned a catch.
    bool m_GebCatchSpawned;
    // The catch itself (server), for the reel minigame's "landed" line.
    EntityAI m_GebCaught;
    // The reel-in minigame's fight, from the hook set until the action ends
    // (geb_reelfight.c). Null when the minigame is off or no fish is on.
    ref GebReelFight m_GebReel;
}

modded class FishingActionReceiveData {
    ref GebFishingSnapshot m_GebSnapshot;
}

modded class ActionFishingNew: ActionContinuousBase {
    override bool SetupAction(PlayerBase player, ActionTarget target, ItemBase item, out ActionData action_data, Param extra_data = null) {
        // Before vanilla's setup, which reserves the rod: a client still
        // waiting for the server's config refuses with nothing to release.
        if (!GebCatchConfigReady())
            return false;
        if (!super.SetupAction(player, target, item, action_data, extra_data))
            return false;
        FishingActionData data = FishingActionData.Cast(action_data);
        if (data && data.m_ContextData && data.m_ContextData.IsValid())
            return true;
        GebRefuseCast(player, action_data);
        // As vanilla's client manager does after a refused setup. The
        // server's would keep the refused data as its current action, and
        // run the action's OnUpdate on it, until its rejection came back from
        // the client.
        action_data = null;
        return false;
    }

    // Nothing can bite: no catch for this water and tackle, or every weight
    // is 0. The player's own game (a client, or offline) refuses first and
    // then never asks the server; the server refuses alone only when its
    // reading of the cast differs from the client's. Vanilla's setup has
    // reserved the rod in the player's hands by now
    // (ActionBase.InventoryReservation, client and offline only) and nothing
    // releases a refused setup's reservation, so the rod stayed locked until
    // it timed out after 5 s. A dedicated server reserves nothing at setup,
    // so the release does nothing there.
    protected void GebRefuseCast(PlayerBase player, ActionData action_data) {
        ClearInventoryReservationEx(action_data);
        if (GebGetDebugLevel() >= 1)
            GebsfishLogger.Debug("Cast refused: nothing can bite here (no catch for this water and tackle, or every weight is 0).", "SetupAction");

        // One chat line per refused cast, the way vanilla's actions report:
        // MessageAction on the player's own game, which a server reaches
        // through ActionBase.SendMessageToClient. The chat translates the key.
        string message = "#STR_action_nothingbiting";
        if (g_Game.IsDedicatedServer())
            SendMessageToClient(player, message);
        else
            player.MessageAction(message);
    }

    // Builds the cast's catching context, on client and server alike. The
    // client (and offline play) reads the world here; on a server,
    // HandleReciveData has already filled in the client's reading -- or the
    // server's own, if the client's didn't match.
    override protected void ComposeLocalContextData(FishingActionData data) {
        if (!data.m_GebSnapshot)
            data.m_GebSnapshot = GebFishingSnapshot.CaptureLocal();
        CatchingContextFishingRodAction.GebSetPendingSnapshot(data.m_GebSnapshot);
        super.ComposeLocalContextData(data);
        CatchingContextFishingRodAction.GebSetPendingSnapshot(null);
    }

    // The snapshot travels with the action start, after vanilla's sea flag.
    override void WriteToContext(ParamsWriteContext ctx, ActionData action_data) {
        super.WriteToContext(ctx, action_data);
        FishingActionData data;
        if (!Class.CastTo(data, action_data))
            return;
        if (!data.m_GebSnapshot)
            data.m_GebSnapshot = GebFishingSnapshot.CaptureLocal();
        data.m_GebSnapshot.Write(ctx);
    }

    override bool ReadFromContext(ParamsReadContext ctx, out ActionReciveData action_recive_data) {
        if (!super.ReadFromContext(ctx, action_recive_data))
            return false;
        FishingActionReceiveData received;
        if (!Class.CastTo(received, action_recive_data))
            return false;
        GebFishingSnapshot snapshot = new GebFishingSnapshot();
        if (!snapshot.Read(ctx))
            return false;
        received.m_GebSnapshot = snapshot;
        return true;
    }

    // Server: adopt the client's reading only when it matches the server's own
    // within tolerance (GebFishingSnapshot.IsCloseTo), so a modified client
    // can't claim a storm on a dry day or another time of day; within the
    // margin it can only shade a boundary (see the constants there). A
    // mismatch can desync that one cast, never cheat it.
    override void HandleReciveData(ActionReciveData action_recive_data, ActionData action_data) {
        super.HandleReciveData(action_recive_data, action_data);
        FishingActionData data = FishingActionData.Cast(action_data);
        if (!data)
            return;

        GebFishingSnapshot own = GebFishingSnapshot.CaptureLocal();
        FishingActionReceiveData received = FishingActionReceiveData.Cast(action_recive_data);
        if (received && received.m_GebSnapshot && received.m_GebSnapshot.IsCloseTo(own)) {
            data.m_GebSnapshot = received.m_GebSnapshot;
            return;
        }

        data.m_GebSnapshot = own;
        if (GebGetDebugLevel() >= 1) {
            string clientReading = "none";
            if (received && received.m_GebSnapshot)
                clientReading = received.m_GebSnapshot.Describe();
            GebsfishLogger.Debug("Client cast conditions (" + clientReading + ") don't match the server's (" + own.Describe() + "); using the server's.", "CastSnapshot");
        }
    }

    // Records whether the reel-in actually produced a catch. Vanilla's result
    // flag can't tell: it reports success while the hook is still on the rod,
    // and a hook lost on that same reel-in is only scheduled for deletion (so
    // it still looks attached) while SpawnAndSetupCatch has already refused to
    // spawn anything. Runs where vanilla calls it: the server, or offline.
    // A whole fish then flies in from the water and flops at the angler's
    // feet (geb_catchlanding.c).
    override protected EntityAI TrySpawnCatch(FishingActionData action_data) {
        EntityAI caught = super.TrySpawnCatch(action_data);
        if (caught) {
            action_data.m_GebCatchSpawned = true;
            action_data.m_GebCaught = caught;
            GebCatchLanding.OnCaught(caught, action_data);
        }
        return caught;
    }

    // ---- reel-in minigame (geb_reelfight.c) -------------------------------
    //
    // Vanilla decides the catch when the player releases the use button: a
    // release during the bite catches, any other misses. With the minigame on,
    // a release during the bite sets the hook and starts a fight instead; the
    // action keeps running in vanilla's "fish biting" loop until the server's
    // result arrives (GebFinishFight). This runs on the client and the server
    // at the same simulation step, as vanilla's own OnEndInput does, so both
    // start the fight together. A miss, and everything with the minigame off,
    // goes to vanilla unchanged.
    override void OnEndInput(ActionData action_data) {
        FishingActionData fad = FishingActionData.Cast(action_data);
        if (fad && fad.m_GebReel)
            return; // the hook is set; vanilla sends no further release
        if (fad && GebCanStartFight(fad)) {
            GebStartFight(fad);
            return;
        }
        super.OnEndInput(action_data);
    }

    // The same moment vanilla would call a catch: the bite is on, the cast is
    // in its waiting or biting loop, and a usable hook is on the rod.
    protected bool GebCanStartFight(FishingActionData fad) {
        if (!GebReelSettings.Enabled())
            return false;
        if (!fad.m_IsSignalActive || !fad.m_ContextData || !fad.m_MainItem)
            return false;
        ActionContinuousBaseCB callback;
        if (!Class.CastTo(callback, fad.m_Callback))
            return false;
        int cbState = callback.GetState();
        if (cbState != HumanCommandActionCallback.STATE_LOOP_ACTION && cbState != HumanCommandActionCallback.STATE_LOOP_LOOP && cbState != HumanCommandActionCallback.STATE_LOOP_LOOP2)
            return false;
        EntityAI hook = fad.m_MainItem.FindAttachmentBySlotName("Hook");
        if (!hook || hook.IsPendingDeletion())
            return false;
        return true;
    }

    protected void GebStartFight(FishingActionData fad) {
        fad.m_GebReel = new GebReelFight();
        fad.m_GebReel.Start(fad);
        // The release that set the hook is the button's state now; the
        // client's reports start again with this fight.
        if (fad.m_Player) {
            fad.m_Player.m_GebReelHold = false;
            fad.m_Player.m_GebReelHoldKnown = false;
        }
        if (!g_Game.IsDedicatedServer())
            GebReelHud.Get();
    }

    // The fight runs on the server (offline too); a client only draws it.
    override void OnUpdate(ActionData action_data) {
        super.OnUpdate(action_data);
        FishingActionData fad = FishingActionData.Cast(action_data);
        if (fad && fad.m_GebReel && g_Game.IsServer() && action_data.m_Player)
            fad.m_GebReel.ServerUpdate(fad, action_data.m_Player.GetDeltaT());
    }

    // The fight's result, on the client and the server at the same simulation
    // step (a sync juncture, GebReelFight.OnResultJuncture). It ends the
    // action the way vanilla's OnEndInput does: m_FishingResult picks the
    // closing animation (1 = the catch comes up) and gebsfish's OnEnd rolls
    // predators and treasure from it as before.
    //  - Landed: vanilla's catch, exactly as an instant catch would be
    //    (hook-loss roll, the catch picked at the cast, bait removal, wear).
    //  - Line snapped: the hook or lure and its bait are lost and the rod
    //    takes the usual wear plus ReelMinigameSnapRodDamage. No catch.
    //  - Got away: the fish threw the hook, as when vanilla lets a bite pass:
    //    the bait is gone, the hook stays. No catch.
    void GebFinishFight(FishingActionData fad, int outcome) {
        GebReelFight fight = fad.m_GebReel;
        if (!fight || fight.m_Applied)
            return;
        fight.m_Applied = true;
        fight.m_Result = outcome;

        if (outcome == GebReelFight.RESULT_LANDED) {
            fad.m_IsSignalActive = true;
            fad.m_FishingResult = EvaluateFishingResult(fad);
        } else {
            if (fad.m_ContextData) {
                if (outcome == GebReelFight.RESULT_SNAPPED)
                    fad.m_ContextData.GebOnLineSnapped(GebReelSettings.SnapRodDamage());
                else
                    fad.m_ContextData.OnSignalPass();
            }
            fad.m_FishingResult = 0;
        }
        if (fad.m_FishingResult != -1)
            fad.m_State = UA_FINISHED;

        if (!g_Game.IsDedicatedServer())
            GebReelHud.OnFightResult(fad, outcome);
        if (outcome == GebReelFight.RESULT_LANDED && g_Game.IsServer() && fad.m_GebCaught)
            GebSendCatch(fad);
    }

    // Server: the action ended after the fight's result was sent but before
    // the client echoed it back (it left, was interrupted in that moment, or
    // dropped the message). A snapped line still costs the tackle and the
    // rod, here and without waiting for the client; a landed fish or an
    // escape that never came back leaves things as they are (no catch).
    protected void GebSettleUnappliedFight(FishingActionData fad) {
        GebReelFight fight = fad.m_GebReel;
        if (!fight.m_Sent || fight.m_Applied)
            return;
        fight.m_Applied = true;
        if (fight.m_Result == GebReelFight.RESULT_SNAPPED && fad.m_ContextData)
            fad.m_ContextData.GebOnLineSnappedServer(GebReelSettings.SnapRodDamage());
        if (GebGetDebugLevel() >= 1)
            GebsfishLogger.Debug("Fishing ended before the fight's result " + fight.m_Result.ToString() + " was applied; settled on the server.", "ReelFight");
    }

    // The landed catch's class and weight, for the HUD's "LANDED!" line.
    protected void GebSendCatch(FishingActionData fad) {
        float kg = 0;
        ItemBase caughtItem = ItemBase.Cast(fad.m_GebCaught);
        if (caughtItem)
            kg = caughtItem.GetWeightEx() / 1000.0;
        if (g_Game.IsMultiplayer())
            GebReelNet.SendCatch(fad.m_Player, fad.m_GebCaught.GetType(), kg);
        else
            GebReelHud.Get().SetCatch(fad.m_GebCaught.GetType(), kg);
    }

    override void OnEnd(ActionData action_data){
        super.OnEnd(action_data);

        FishingActionData fad;
        if (!Class.CastTo(fad, action_data))
            return;

        if (fad.m_GebReel && g_Game.IsServer())
            GebSettleUnappliedFight(fad);

        // Vanilla OnEnd already resets the rod animation.

        if (!fad.m_Player || !g_Game.IsServer())
            return;

        if (!m_gebsConfig || !m_gebsConfig.General || !m_gebsConfig.General.PredatorSettings)
            return;

        // -1 means no evaluated reel-in (for example, an interrupted cast).
        // Only completed outcomes qualify for predator or treasure rolls.
        if (fad.m_FishingResult != 0 && fad.m_FishingResult != 1)
            return;

        // "Caught" means a catch actually spawned (TrySpawnCatch above), not
        // vanilla's m_FishingResult == 1 -- that is also 1 when the hook was
        // lost on the same reel-in and nothing came up.
        bool caught = fad.m_GebCatchSpawned;

        // Predator spawn chance is split by outcome:
        //   - Caught something -> PredatorSpawnChanceFishing
        //   - Caught nothing   -> PredatorSpawnChanceFailCatch
        // GebsPredatorSpawner.TrySpawn handles the chance roll, predator
        // selection, position search, multi-instance spawning, warning sound
        // RPC, and player chat warning. Caller just picks the right chance.
        float chance;
        if (caught) {
            chance = m_gebsConfig.General.PredatorSettings.PredatorSpawnChanceFishing;
        } else {
            chance = m_gebsConfig.General.PredatorSettings.PredatorSpawnChanceFailCatch;

            if (GebGetDebugLevel() >= 1) {
                GebsfishLogger.Debug("Cast caught nothing; rolling fail-catch predator chance (" + chance + ").", "PredatorSpawnFishing");
            }
        }

        GebsPredatorSpawner.TrySpawn(fad.m_Player, chance, "PredatorSpawnFishing");

        // Ultra-rare treasure, rolled only when something was actually caught --
        // a failed cast shouldn't hand out loot. Deliberately independent of the
        // fish pool: it has its own probability rather than being a yield
        // competing with the species, so tuning it never quietly starves
        // anything else, and it can be set far finer than the catch pool's 0-25
        // integer weights allow.
        if (caught)
            GebsTreasureSpawner.TryPull(fad.m_Player, fad.m_MainItem, "Treasure");
    }
}

// A trap can synchronize before configuration or carry an invalid index.
// Skip cosmetic effects until its yield can be resolved.
modded class TrapSpawnBase {
    override protected void PlayCatchSound(YieldItemBase yItem) {
        if (GebCatchConfigReady() && yItem)
            super.PlayCatchSound(yItem);
    }
    override protected void PlayCatchNoise(YieldItemBase yItem) {
        if (yItem)
            super.PlayCatchNoise(yItem);
    }
    override protected void PlayCatchParticleSynced(YieldItemBase yItem) {
        if (yItem)
            super.PlayCatchParticleSynced(yItem);
    }
}
