#pragma once
#include "game/rdr/Pools.hpp"
#include <network/InFrame.hpp>

namespace rage
{
	class rlMetric;
	class netEventMgr;
	class datBitBuffer;
	class netObject;
	class netSyncTree;
	class rlGamerInfo;
	class netConnectionManager;
	class netPeerAddress;
	class netRpcBuilder;
	class netRpcReaderContext;
	class netRpcReader;
	class rlGamerHandle;
}

class CNetGamePlayer;
enum class NetEventType;
class CScriptedGameEvent;
enum class NetObjType;
class CPed;
class CNetworkScServerConnection;
class CProjectBaseSyncDataNode;
class CSyncDataWriter;

namespace YimMenu
{
	class Player;
	class SyncNodeId;
}

namespace YimMenu::Hooks
{
	namespace Anticheat
	{
		extern bool SendMetric(void* manager, rage::rlMetric* metric);
		extern void QueueDependency(__int64 dependency);
		extern bool UnkFunction(__int64 cb);
	}

	namespace Protections
	{
		extern bool ShouldBlockSync(rage::netSyncTree* tree, NetObjType type, rage::netObject* object);
		extern void LogSyncNode(CProjectBaseSyncDataNode* node, SyncNodeId& id, NetObjType type, rage::netObject* object, Player& sender);

		extern void HandleNetGameEvent(rage::netEventMgr* pEventMgr, CNetGamePlayer* pSourcePlayer, CNetGamePlayer* pTargetPlayer, NetEventType type, int index, int handledBits, std::int16_t unk, rage::datBitBuffer* buffer);
		extern int HandleCloneCreate(void* mgr, CNetGamePlayer* sender, uint16_t objectType, uint16_t objectId, int flags, void* guid, rage::datBitBuffer* buffer, int a8, int a9, bool isQueued);
		extern int GetCloneCreateResponse(void* mgr, CNetGamePlayer* sender, CNetGamePlayer* reciever, uint16_t objectId, int flags, uint16_t objectType, rage::datBitBuffer* buffer, int a8, void* guid, bool isQueued);
		extern int HandleCloneSync(void* mgr, CNetGamePlayer* src, CNetGamePlayer* dst, uint16_t objectType, uint16_t objectId, rage::datBitBuffer* buffer, int a7, int a8, void* a9);
		extern bool PackCloneCreate(void* mgr, rage::netObject* object, CNetGamePlayer* dst, rage::datBitBuffer* buffer);
		extern bool CanApplyData(rage::netSyncTree* tree, rage::netObject* object);
		extern void ResetSyncNodes();
		extern bool HandleScriptedGameEvent(CScriptedGameEvent* event, CNetGamePlayer* src, CNetGamePlayer* dst);
		extern int AddObjectToCreationQueue(void* mgr, CNetGamePlayer* src, CNetGamePlayer* dst, NetObjType type, std::uint16_t net_id, int flags, void* a7, void* guid, int a9);
		extern bool ReceiveNetMessage(void* a1, rage::netConnectionManager* ncm, rage::netConnection::InFrame* frame);
		extern void HandlePresenceEvent(int localGamerIndex, __int64 data, __int64 source);
		extern bool PPostMessage(int localGamerIndex, rage::rlGamerHandle* recipients, int numRecipients, const char* msg, unsigned int ttlSeconds);
		extern bool SerializeServerRPC(rage::netRpcBuilder* builder, void* a2, const char* message, void* def, void* structure, const char* RPCGuid, void* a7);
		extern void DeserializeServerMessage(rage::netRpcReaderContext* ctx, void* def, void* structure);
		extern bool ReceiveServerMessage(void* a1, rage::netRpcReader* message);
		extern bool ReceiveArrayUpdate(void* array, CNetGamePlayer* sender, rage::datBitBuffer* buffer, int size, int16_t cycle);
		extern void* CreatePoolItem(rage::fwBasePool* pool, int size);
		extern int HandleCloneRemove(void* mgr, CNetGamePlayer* sender, CNetGamePlayer* target, uint16_t objectId, int ownershipToken, bool unk);
		extern void SetTreeErrored(rage::netSyncTree* tree, bool errored);
		extern void PhysicsHandleLassoAttachment(void* inst, void* attachment);
		extern void DecideConnectionMethod(void* _this, void* a2);
		extern bool HandlePeerRelayPacket(__int64 _this, __int64 netSockFrom, void* buffer, unsigned int sizeOfBuffer);
		extern void UnpackPacket(__int64 _this, netAddress* sender, void* buffer, unsigned int sizeOfBuffer, bool allowRelayOverride);
		extern void UpdateEndpointAddress(__int64 _this, void* peerID, netAddress* addrOrig, netAddress* relayAddrOrig);
		extern bool CanCreateNetworkObject(NetObjType type, int count, bool mission, bool a4, bool a5);
		extern bool DetachCrashPatch(uint64_t trailer, uint16_t flag, uint64_t r8);
	}

	namespace Misc
	{
		extern void ThrowFatalError(int code, int fileHash, int fileLine);
		extern int GetPoolSize(void* config, std::uint32_t hash, int def);
		extern bool IsAnimSceneInScope(rage::netObject* scene, CNetGamePlayer* player, int* reason);
	}

	namespace Info
	{
		extern void PlayerHasJoined(CNetGamePlayer* player);
		extern void PlayerHasLeft(CNetGamePlayer* player);
	}
}
