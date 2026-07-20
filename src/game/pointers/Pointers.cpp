#include "Pointers.hpp"
#include "core/memory/ModuleMgr.hpp"
#include "core/memory/PatternScanner.hpp"
#include "util/Joaat.hpp"

#include <network/CNetObjectMgr.hpp>

namespace YimMenu
{
    bool Pointers::Init()
    {
        const auto rdr2 = ModuleMgr.Get("RDR2.exe"_J);
        if (!rdr2)
        {
            LOG(FATAL) << "Could not find RDR2.exe, is this RDR2?";
            return false;
        }

        auto scanner = PatternScanner(rdr2);

        constexpr auto isSessionStartedPtrn = Pattern<"40 38 35 ? ? ? ? 74 4D">("IsSessionStarted");
        scanner.Add(isSessionStartedPtrn, [this](PointerCalculator ptr) {
            IsSessionStarted = ptr.Add(3).Rip().As<bool*>();
        });

        constexpr auto scriptGlobalsPtrn = Pattern<"48 8D 15 ? ? ? ? 48 8B 1D ? ? ? ? 8B 3D">("ScriptGlobals");
        scanner.Add(scriptGlobalsPtrn, [this](PointerCalculator ptr) {
            ScriptGlobals = ptr.Add(3).Rip().As<int64_t**>();
        });

        constexpr auto getLocalPedPtrn = Pattern<"8A 05 ? ? ? ? 33 D2 84 C0 74 39 48 8B 0D ? ? ? ? 4C 8B 05 ? ? ? ? 48 C1 C9 05 48 C1 C1 20 4C 33 C1 8B C1 83 E0 1F 49 C1 C0 20 FF C0 8A C8 8A 05 ? ? ? ? 49 D3 C0 84 C0 74 06 49 8B D0 48 F7 D2 48 8B 42">("GetLocalPed");
        scanner.Add(getLocalPedPtrn, [this](PointerCalculator ptr) {
            GetLocalPed = ptr.As<Functions::GetLocalPed>();
        });

        constexpr auto getModelInfoPtrn = Pattern<"3B 05 ? ? ? ? 7D ? 83 E1">("GetModelInfo");
        scanner.Add(getModelInfoPtrn, [this](PointerCalculator ptr) {
            GetModelInfo = ptr.Sub(0x43).As<Functions::GetModelInfo>();
        });

        constexpr auto handleToPtrPtrn = Pattern<"E8 ? ? ? ? 45 8D 47 04">("HandleToPtr");
        scanner.Add(handleToPtrPtrn, [this](PointerCalculator ptr) {
            HandleToPtr = ptr.Add(1).Rip().As<Functions::HandleToPtr>();
        });

        constexpr auto ptrToHandlePtrn = Pattern<"E8 ? ? ? ? F3 0F 10 0D ? ? ? ? 48 8D 4D DF 8B 5B 40">("PtrToHandle");
        scanner.Add(ptrToHandlePtrn, [this](PointerCalculator ptr) {
            PtrToHandle = ptr.Add(1).Rip().As<Functions::PtrToHandle>();
        });

        constexpr auto getNetObjectByIdPtrn = Pattern<"E8 ? ? ? ? 48 85 C0 74 20 80 78 47 00">("GetNetObjectById");
        scanner.Add(getNetObjectByIdPtrn, [this](PointerCalculator ptr) {
            GetNetObjectById = ptr.Add(1).Rip().As<Functions::GetNetObjectById>();
        });

        constexpr auto getNetworkPlayerFromPidPtrn = Pattern<"E8 ? ? ? ? B2 01 8B CB 48 8B F8">("GetNetworkPlayerFromPid");
        scanner.Add(getNetworkPlayerFromPidPtrn, [this](PointerCalculator ptr) {
            GetNetPlayerFromPid = ptr.Add(1).Rip().As<Functions::GetNetworkPlayerFromPid>();
        });

        constexpr auto sendVoicePacketPtrn = Pattern<"4C 8D 8C 24 B0 00 00 00 45 8B C4">("SendVoicePacket");
        scanner.Add(sendVoicePacketPtrn, [this](PointerCalculator ptr) {
            GetPeerAddressByMessageId = ptr.Sub(0x18).Rip().As<Functions::GetPeerAddressByMessageId>();
        });

        constexpr auto scSessionPtrn = Pattern<"3B 1D ? ? ? ? 76 60">("ScSession");
        scanner.Add(scSessionPtrn, [this](PointerCalculator ptr) {
            ScSession = ptr.Add(0xB).Rip().As<CNetworkScSession**>();
        });

        constexpr auto trainConfigsPtrn = Pattern<"41 39 09 74 11">("TrainConfigs");
        scanner.Add(trainConfigsPtrn, [this](PointerCalculator ptr) {
            TrainConfigs = ptr.Sub(0xA).Rip().As<CTrainConfigs*>();
        });

        constexpr auto networkPlayerMgrPtrn = Pattern<"48 89 5C 24 08 57 48 83 EC 30 48 8B ? ? ? ? 01 8A D9 80 F9 20">("NetworkPlayerMgr");
        scanner.Add(networkPlayerMgrPtrn, [this](PointerCalculator ptr) {
            NetworkPlayerMgr = *ptr.Add(0xD).Rip().As<CNetworkPlayerMgr**>();
        });

        constexpr auto networkObjectMgrPtrn = Pattern<"74 44 0F B7 56 40">("NetworkObjectMgr");
        scanner.Add(networkObjectMgrPtrn, [this](PointerCalculator ptr) {
            NetworkObjectMgr = ptr.Add(0xC).Rip().As<CNetworkObjectMgr**>();
        });

        constexpr auto pedPoolPtrn = Pattern<"0F 28 F0 48 85 DB 74 56 8A 05 ? ? ? ? 84 C0 75 05">("PedPool");
        scanner.Add(pedPoolPtrn, [this](PointerCalculator ptr) {
            PedPool = ptr.Add(10).Rip().As<PoolEncryption*>();
        });

        constexpr auto objectPoolPtrn = Pattern<"3C 05 75 67">("ObjectPool");
        scanner.Add(objectPoolPtrn, [this](PointerCalculator ptr) {
            ObjectPool = ptr.Add(20).Rip().As<PoolEncryption*>();
        });

        constexpr auto vehiclePoolPtrn = Pattern<"48 83 EC 20 8A 05 ? ? ? ? 45 33 E4">("VehiclePool");
        scanner.Add(vehiclePoolPtrn, [this](PointerCalculator ptr) {
            VehiclePool = ptr.Add(6).Rip().As<PoolEncryption*>();
        });

        constexpr auto sendMetricPtrn = Pattern<"48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 20 48 8B F1 48 8B FA B1">("SendMetric");
        scanner.Add(sendMetricPtrn, [this](PointerCalculator ptr) {
            SendMetric = ptr.As<PVOID*>();
        });

        constexpr auto vmDetectionCallbackPtrn = Pattern<"48 8B 0D ? ? ? ? E8 ? ? ? ? 48 8B 0D ? ? ? ? 8D 7E">("VmDetectionCallback");
        scanner.Add(vmDetectionCallbackPtrn, [this](PointerCalculator ptr) {
            auto loc                = ptr.Add(3).Rip().As<uint8_t*>();
            VmDetectionCallback     = (PVOID*)loc;
            RageSecurityInitialized = (bool*)(loc - 6);
        });

        constexpr auto queueDependencyPtrn = Pattern<"E8 ? ? ? ? EB 43 8A 43 54">("QueueDependency");
        scanner.Add(queueDependencyPtrn, [this](PointerCalculator ptr) {
            QueueDependency = ptr.Add(1).Rip().As<PVOID>();
        });

        constexpr auto unkFunctionPtrn = Pattern<"40 53 48 83 EC 20 48 8B 59 20 48 8B 43 08 48 8B 4B">("UnkFunction");
        scanner.Add(unkFunctionPtrn, [this](PointerCalculator ptr) {
            UnkFunction = ptr.As<PVOID>();
        });

        constexpr auto handleNetGameEventPtrn = Pattern<"E8 ? ? ? ? F6 43 28 01 74 05 8B 7B 0C EB 03 8B 7B 14 48 8B CB E8 ? ? ? ? 2B F8 83 FF 28 0F 8D C9 FE FF FF">("HandleNetGameEvent");
        scanner.Add(handleNetGameEventPtrn, [this](PointerCalculator ptr) {
            HandleNetGameEvent = ptr.Add(1).Rip().As<PVOID>();
        });

        constexpr auto sendEventAckPtrn = Pattern<"E8 ? ? ? ? F6 43 32 01 74 4B">("SendEventAck");
        scanner.Add(sendEventAckPtrn, [this](PointerCalculator ptr) {
            SendEventAck = ptr.Add(1).Rip().As<Functions::SendEventAck>();
        });

        constexpr auto handleCloneCreatePtrn = Pattern<"48 8B C4 48 89 58 08 48 89 68 10 48 89 70 20 66 44 89 40 18 57 41 54 41 55 41 56 41 57 48 83">("HandleCloneCreate");
        scanner.Add(handleCloneCreatePtrn, [this](PointerCalculator ptr) {
            HandleCloneCreate = ptr.As<PVOID>();
        });

        constexpr auto handleCloneSyncPtrn = Pattern<"48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 57 41 56 41 57 48 83 EC 40 4C 8B F2">("HandleCloneSync");
        scanner.Add(handleCloneSyncPtrn, [this](PointerCalculator ptr) {
            HandleCloneSync = ptr.As<PVOID>();
        });

        constexpr auto getCloneCreateResponsePtrn = Pattern<"8D 45 F8 1B F6 66 44 3B F0">("GetCloneCreateResponse");
        scanner.Add(getCloneCreateResponsePtrn, [this](PointerCalculator ptr) {
            GetCloneCreateResponse = ptr.Sub(0x5F).As<PVOID>();
        });

        constexpr auto canApplyDataPtrn = Pattern<"48 8B C4 48 89 58 08 48 89 70 10 48 89 78 18 4C 89 70 20 41 57 48 83 EC 30 4C 8B FA">("CanApplyData");
        scanner.Add(canApplyDataPtrn, [this](PointerCalculator ptr) {
            CanApplyData = ptr.As<PVOID>();
        });

        constexpr auto packCloneCreatePtrn = Pattern<"FF 90 90 01 00 00 33 DB">("PackCloneCreate");
        scanner.Add(packCloneCreatePtrn, [this](PointerCalculator ptr) {
            PackCloneCreate = ptr.Sub(0x34).As<PVOID>();
        });

        constexpr auto getSyncTreeForTypePtrn = Pattern<"0F B7 CA 83 F9">("GetSyncTreeForType");
        scanner.Add(getSyncTreeForTypePtrn, [this](PointerCalculator ptr) {
            GetSyncTreeForType = ptr.As<Functions::GetSyncTreeForType>();
        });

        constexpr auto resetSyncNodesPtrn = Pattern<"E8 ? ? ? ? E8 ? ? ? ? B9 0E 00 00 00 E8 ? ? ? ? 48 8B CB E8 ? ? ? ? E8 ? ? ? ? B9 0F 00 00 00 E8 ? ? ? ? E8">("ResetSyncNodes");
        scanner.Add(resetSyncNodesPtrn, [this](PointerCalculator ptr) {
            ResetSyncNodes = ptr.Add(1).Rip().As<PVOID>();
        });

        constexpr auto handleScriptedGameEventPtrn = Pattern<"40 53 48 81 EC 10 02 00 00 48 8B D9 48 8B">("HandleScriptedGameEvent");
        scanner.Add(handleScriptedGameEventPtrn, [this](PointerCalculator ptr) {
            HandleScriptedGameEvent = ptr.As<PVOID>();
        });

        constexpr auto addObjectToCreationQueuePtrn = Pattern<"0F 83 00 01 00 00 4D 8B C8">("AddObjectToCreationQueue");
        scanner.Add(addObjectToCreationQueuePtrn, [this](PointerCalculator ptr) {
            AddObjectToCreationQueue = ptr.Sub(0x2C).As<PVOID>();
        });

        constexpr auto receiveNetMessagePtrn = Pattern<"E8 ?? ?? ?? ?? EB 24 48 8D B7 90 02 00 00">("ReceiveNetMessage");
        scanner.Add(receiveNetMessagePtrn, [this](PointerCalculator ptr) {
            ReceiveNetMessage = ptr.Add(1).Rip().As<PVOID>();
        });

        constexpr auto handlePresenceEventPtrn = Pattern<"0F 84 00 03 00 00 85 C9">("HandlePresenceEvent");
        scanner.Add(handlePresenceEventPtrn, [this](PointerCalculator ptr) {
            HandlePresenceEvent = ptr.Sub(0x34).As<PVOID>();
        });

        constexpr auto postMessagePtrn = Pattern<"E8 ?? ?? ?? ?? EB 35 C7 44 24 20 D9 7A 70 E1">("PostPresenceMessage");
        scanner.Add(postMessagePtrn, [this](PointerCalculator ptr) {
            PostPresenceMessage = ptr.Add(1).Rip().As<Functions::PostPresenceMessage>();
        });

        constexpr auto receiveArrayUpdatePtrn = Pattern<"48 89 5C 24 10 55 56 57 41 54 41 55 41 56 41 57 48 8B EC 48 83 EC 50 48 8B D9 45">("ReceiveArrayUpdate");
        scanner.Add(receiveArrayUpdatePtrn, [this](PointerCalculator ptr) {
            ReceiveArrayUpdate = ptr.As<PVOID>();
        });

        constexpr auto createPoolItemPtrn = Pattern<"BA EF 4F 91 02">("CreatePoolItem");
        scanner.Add(createPoolItemPtrn, [this](PointerCalculator ptr) {
            CreatePoolItem = ptr.Sub(0x19).As<PVOID>();
        });

        constexpr auto handleCloneRemovePtrn = Pattern<"48 8B C4 48 89 58 ? 48 89 68 ? 48 89 70 ? 48 89 78 ? 41 54 41 56 41 57 48 81 EC ? ? ? ? 4D 8B E0 4C 8B FA">("HandleCloneRemove");
        scanner.Add(handleCloneRemovePtrn, [this](PointerCalculator ptr) {
            HandleCloneRemove = ptr.As<PVOID>();
        });

        constexpr auto setTreeErroredPtrn = Pattern<"80 BB 9C 01 00 00 00 74 0B">("SetTreeErrored");
        scanner.Add(setTreeErroredPtrn, [this](PointerCalculator ptr) {
            SetTreeErrored = ptr.Add(0x10).Rip().As<PVOID>();
        });

        constexpr auto physicsHandleLassoAttachmentPtrn = Pattern<"EB 3B 40 84 ED 74 36">("PhysicsHandleLassoAttachment");
        scanner.Add(physicsHandleLassoAttachmentPtrn, [this](PointerCalculator ptr) {
            PhysicsHandleLassoAttachment = ptr.Sub(4).Rip().As<PVOID>();
        });

        constexpr auto decideConnectionMethodPtrn = Pattern<"81 7D 30 98 3A 00 00 76 06">("DecideConnectionMethod");
        scanner.Add(decideConnectionMethodPtrn, [this](PointerCalculator ptr) {
            DecideConnectionMethod = ptr.Sub(0x90).As<PVOID>();
            DecideConnectionMethodJmp = ptr.Sub(0x6).As<char*>();
            DecideConnectionMethodDefVal = ptr.Add(0x83).As<char*>();
        });

        constexpr auto handlePeerRelayPacketPtrn = Pattern<"48 8B C4 48 89 58 ? 48 89 68 ? 48 89 70 ? 57 48 83 EC ? F6 81 ? ? ? ? ? 41 8B F9">("HandlePeerRelayPacket");
        scanner.Add(handlePeerRelayPacketPtrn, [this](PointerCalculator ptr) {
            HandlePeerRelayPacket = ptr.As<PVOID>();
        });

        constexpr auto unpackPacketPtrn = Pattern<"48 89 5C 24 ? 55 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? 41 8D 41">("UnpackPacket");
        scanner.Add(unpackPacketPtrn, [this](PointerCalculator ptr) {
            UnpackPacket = ptr.As<PVOID>();
        });

        constexpr auto updateEndpointAddressPtrn = Pattern<"48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 55 41 56 41 57 48 8B EC 48 81 EC ? ? ? ? 4C 8D B9">("UpdateEndpointAddress");
        scanner.Add(updateEndpointAddressPtrn, [this](PointerCalculator ptr) {
            UpdateEndpointAddress = ptr.As<PVOID>();
        });

        constexpr auto canCreateNetworkObjectPtrn = Pattern<"B8 81 00 20 00 85 FF">("CanCreateNetworkObject");
        scanner.Add(canCreateNetworkObjectPtrn, [this](PointerCalculator ptr) {
            CanCreateNetworkObject = ptr.Sub(0x26).As<PVOID>();
            MaxNetworkPeds = ptr.Add(0x60).As<int*>();
        });

        constexpr auto DetachCrashPatchPtrn = Pattern<"48 85 FF 74 73 41 8B EC 66 44 3B A7 ? ? ? ? 73">("DetachCrashPatch");
        scanner.Add(DetachCrashPatchPtrn, [this](PointerCalculator ptr) {
            DetachCrashPatch = ptr.Sub(0x18B).As<PVOID>();
        });

        constexpr auto throwFatalErrorPtrn = Pattern<"48 83 EC 28 45 33 C9 E8 ? ? ? ? CC">("ThrowFatalError");
        scanner.Add(throwFatalErrorPtrn, [this](PointerCalculator ptr) {
            ThrowFatalError = ptr.As<PVOID>();
        });

        constexpr auto isAnimSceneInScopePtrn = Pattern<"74 78 4C 8B 03 48 8B CB">("IsAnimSceneInScope");
        scanner.Add(isAnimSceneInScopePtrn, [this](PointerCalculator ptr) {
            IsAnimSceneInScope = ptr.Sub(0x37).As<PVOID>();
        });

        constexpr auto getPoolSizePtrn = Pattern<"BA F7 01 22 5F">("GetPoolSize");
        scanner.Add(getPoolSizePtrn, [this](PointerCalculator ptr) {
            GetPoolSize = ptr.Add(0xC).Rip().As<PVOID>();
        });

        constexpr auto playerHasJoinedPtrn = Pattern<"E8 ? ? ? ? 8A 4B 19 48 8B 45 38">("PlayerHasJoined");
        scanner.Add(playerHasJoinedPtrn, [this](PointerCalculator ptr) {
            PlayerHasJoined = ptr.Add(1).Rip().As<PVOID>();
        });

        constexpr auto playerHasLeftPtrn = Pattern<"E8 ? ? ? ? 48 8B 0D ? ? ? ? 48 8B 57 08">("PlayerHasLeft");
        scanner.Add(playerHasLeftPtrn, [this](PointerCalculator ptr) {
            PlayerHasLeft = ptr.Add(1).Rip().As<PVOID>();
        });

        constexpr auto addExplosionBypass = Pattern<"0F 84 ? ? ? ? 44 38 3D ? ? ? ? 75 14">("AddExplosionBypass");
        scanner.Add(addExplosionBypass, [this](PointerCalculator ptr) {
            ExplosionBypass = ptr.Add(9).Rip().As<bool*>();
        });

        constexpr auto receiveServerMessagePtrn = Pattern<"48 89 5C 24 08 57 48 83 EC 20 48 8B 02 48 8B F9 48 8B CA 48 8B DA FF 50 ?? 48 8B C8">("ReceiveServerMessage");
        scanner.Add(receiveServerMessagePtrn, [this](PointerCalculator ptr) {
            ReceiveServerMessage = ptr.As<PVOID>();
        });

        constexpr auto serializeServerRPCPtrn = Pattern<"48 89 5C 24 08 57 48 83 EC 30 48 8B 44 24 70">("SerializeServerRPC");
        scanner.Add(serializeServerRPCPtrn, [this](PointerCalculator ptr) {
            SerializeServerRPC = ptr.As<PVOID>();
        });

        // fixes crash at CNetObjPed::SetPedWeaponComponentData
        constexpr auto weaponComponentPatchPtrn = Pattern<"0F 85 9E 00 00 00 45 39 19">("WeaponComponentPatch");
        scanner.Add(weaponComponentPatchPtrn, [this](PointerCalculator ptr) {
            *ptr.Add(9).As<uint16_t*>() = 0x377C;
            *ptr.Add(0x15).As<uint16_t*>() = 0x2B7D;
        });

        if (!scanner.Scan())
        {
            LOG(FATAL) << "Pattern scan failed";
            return false;
        }

        LOG(INFO) << "Pointers initialized";
        return true;
    }
}
