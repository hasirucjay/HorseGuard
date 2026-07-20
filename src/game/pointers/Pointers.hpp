#pragma once

#include <rage/atArray.hpp>
#include <rage/vector.hpp>
#include <windows.h>

class CNetGamePlayer;
class CPed;
class CNetworkPlayerMgr;
class CNetworkObjectMgr;
class PoolEncryption;
class CTrainConfigs;

namespace rage
{
	class netEventMgr;
	class netSyncTree;
	class netObject;
	class rlGamerInfo;
	class netConnectionManager;
	class netPeerAddress;
	class rlGamerHandle;
	class datBitBuffer;
	class fwEntity;
	class rlGamerInfoBase;
	class rlTaskStatus;
}

class CNetworkScSession;

namespace YimMenu
{
	namespace Functions
	{
		using SendEventAck = void (*)(rage::netEventMgr* eventMgr, void* event, CNetGamePlayer* sourcePlayer, CNetGamePlayer* targetPlayer, int eventIndex, int handledBitset);
		using GetLocalPed = CPed* (*)();
		using GetSyncTreeForType = rage::netSyncTree* (*)(void* netObjMgr, uint16_t type);
		using GetNetworkPlayerFromPid = CNetGamePlayer* (*)(uint8_t player);
		using GetNetObjectById = rage::netObject* (*)(uint16_t id);
		using PostPresenceMessage = bool (*)(int localGamerIndex, rage::rlGamerInfo* recipients, int numRecipients, const char* msg, unsigned int ttlSeconds);
		using HandleToPtr = void* (*)(int handle);
		using PtrToHandle = int (*)(void* pointer);
		using ReadBitBufferArray = bool (*)(rage::datBitBuffer* buffer, PVOID read, int bits, int unk);
		using GetModelInfo = void* (*)(uint32_t hash, uint32_t* unk);
		using GetPeerAddressByMessageId = rage::netPeerAddress* (*)(rage::netConnectionManager* cxn_mgr, int msg_id);
	};

	struct PointerData
	{
		// Core
		bool* IsSessionStarted;
		std::int64_t** ScriptGlobals;
		Functions::GetLocalPed GetLocalPed;
		Functions::GetModelInfo GetModelInfo;
		Functions::HandleToPtr HandleToPtr;
		Functions::PtrToHandle PtrToHandle;
		Functions::GetNetObjectById GetNetObjectById;
		Functions::GetNetworkPlayerFromPid GetNetPlayerFromPid;
		Functions::GetPeerAddressByMessageId GetPeerAddressByMessageId;
		CNetworkScSession** ScSession;
		CTrainConfigs* TrainConfigs;
		CNetworkPlayerMgr* NetworkPlayerMgr;
		CNetworkObjectMgr** NetworkObjectMgr;

		// Pools
		PoolEncryption* PedPool;
		PoolEncryption* ObjectPool;
		PoolEncryption* VehiclePool;
		int* MaxNetworkPeds;

		// Security
		PVOID SendMetric;
		bool* RageSecurityInitialized;
		PVOID* VmDetectionCallback;
		PVOID QueueDependency;
		PVOID UnkFunction;

		// Protections
		PVOID HandleNetGameEvent;
		Functions::SendEventAck SendEventAck;
		PVOID HandleCloneCreate;
		PVOID HandleCloneSync;
		PVOID GetCloneCreateResponse;
		PVOID CanApplyData;
		PVOID PackCloneCreate;
		Functions::GetSyncTreeForType GetSyncTreeForType;
		PVOID ResetSyncNodes;
		PVOID HandleScriptedGameEvent;
		PVOID AddObjectToCreationQueue;
		PVOID ReceiveNetMessage;
		PVOID ReceiveServerMessage;
		PVOID SerializeServerRPC;
		PVOID ReceiveArrayUpdate;
		PVOID CreatePoolItem;
		PVOID HandleCloneRemove;
		PVOID SetTreeErrored;
		PVOID PhysicsHandleLassoAttachment;
		PVOID DecideConnectionMethod;
		char* DecideConnectionMethodJmp;
		char* DecideConnectionMethodDefVal;
		PVOID HandlePeerRelayPacket;
		PVOID UnpackPacket;
		PVOID UpdateEndpointAddress;
		PVOID CanCreateNetworkObject;
		PVOID DetachCrashPatch;
		PVOID HandlePresenceEvent;
		Functions::PostPresenceMessage PostPresenceMessage;

		// Misc
		PVOID ThrowFatalError;
		PVOID GetPoolSize;
		PVOID IsAnimSceneInScope;
		PVOID PlayerHasJoined;
		PVOID PlayerHasLeft;

		// Patches
		bool* ExplosionBypass;
	};

	struct Pointers : PointerData
	{
		bool Init();
	};

	inline YimMenu::Pointers Pointers;
}
