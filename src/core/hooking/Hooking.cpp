#include "Hooking.hpp"

#include "BaseHook.hpp"
#include "DetourHook.hpp"
#include "core/memory/ModuleMgr.hpp"
#include "game/hooks/Hooks.hpp"
#include "game/pointers/Pointers.hpp"

namespace YimMenu
{
	Hooking::Hooking()
	{
	}

	Hooking::~Hooking()
	{
		DestroyImpl();
	}

	bool Hooking::Init()
	{
		return GetInstance().InitImpl();
	}

	void Hooking::Destroy()
	{
		GetInstance().DestroyImpl();
	}

	bool Hooking::InitImpl()
	{
		// Anticheat
		BaseHook::Add<Hooks::Anticheat::SendMetric>(new DetourHook("SendMetric", Pointers.SendMetric, Hooks::Anticheat::SendMetric));
		BaseHook::Add<Hooks::Anticheat::QueueDependency>(new DetourHook("QueueDependency", Pointers.QueueDependency, Hooks::Anticheat::QueueDependency));
		BaseHook::Add<Hooks::Anticheat::UnkFunction>(new DetourHook("UnkFunction", Pointers.UnkFunction, Hooks::Anticheat::UnkFunction));

		// Misc
		BaseHook::Add<Hooks::Misc::ThrowFatalError>(new DetourHook("ThrowFatalError", Pointers.ThrowFatalError, Hooks::Misc::ThrowFatalError));
		BaseHook::Add<Hooks::Misc::GetPoolSize>(new DetourHook("GetPoolSize", Pointers.GetPoolSize, Hooks::Misc::GetPoolSize));
		BaseHook::Add<Hooks::Misc::IsAnimSceneInScope>(new DetourHook("IsAnimSceneInScope", Pointers.IsAnimSceneInScope, Hooks::Misc::IsAnimSceneInScope));

		// Info (player tracking)
		BaseHook::Add<Hooks::Info::PlayerHasJoined>(new DetourHook("PlayerHasJoined", Pointers.PlayerHasJoined, Hooks::Info::PlayerHasJoined));
		BaseHook::Add<Hooks::Info::PlayerHasLeft>(new DetourHook("PlayerHasLeft", Pointers.PlayerHasLeft, Hooks::Info::PlayerHasLeft));

		// Protections
		BaseHook::Add<Hooks::Protections::HandleNetGameEvent>(new DetourHook("HandleNetGameEvent", Pointers.HandleNetGameEvent, Hooks::Protections::HandleNetGameEvent));
		BaseHook::Add<Hooks::Protections::HandleCloneCreate>(new DetourHook("HandleCloneCreate", Pointers.HandleCloneCreate, Hooks::Protections::HandleCloneCreate));
		BaseHook::Add<Hooks::Protections::HandleCloneSync>(new DetourHook("HandleCloneSync", Pointers.HandleCloneSync, Hooks::Protections::HandleCloneSync));
		BaseHook::Add<Hooks::Protections::GetCloneCreateResponse>(new DetourHook("GetCloneCreateResponse", Pointers.GetCloneCreateResponse, Hooks::Protections::GetCloneCreateResponse));
		BaseHook::Add<Hooks::Protections::CanApplyData>(new DetourHook("CanApplyData", Pointers.CanApplyData, Hooks::Protections::CanApplyData));
		BaseHook::Add<Hooks::Protections::ResetSyncNodes>(new DetourHook("ResetSyncNodes", Pointers.ResetSyncNodes, Hooks::Protections::ResetSyncNodes));
		BaseHook::Add<Hooks::Protections::HandleScriptedGameEvent>(new DetourHook("HandleScriptedGameEvent", Pointers.HandleScriptedGameEvent, Hooks::Protections::HandleScriptedGameEvent));
		BaseHook::Add<Hooks::Protections::AddObjectToCreationQueue>(new DetourHook("AddObjectToCreationQueue", Pointers.AddObjectToCreationQueue, Hooks::Protections::AddObjectToCreationQueue));
		BaseHook::Add<Hooks::Protections::ReceiveNetMessage>(new DetourHook("ReceiveNetMessage", Pointers.ReceiveNetMessage, Hooks::Protections::ReceiveNetMessage));
		BaseHook::Add<Hooks::Protections::HandlePresenceEvent>(new DetourHook("HandlePresenceEvent", Pointers.HandlePresenceEvent, Hooks::Protections::HandlePresenceEvent));
		BaseHook::Add<Hooks::Protections::PPostMessage>(new DetourHook("PostMessage", Pointers.PostPresenceMessage, Hooks::Protections::PPostMessage));
		BaseHook::Add<Hooks::Protections::SerializeServerRPC>(new DetourHook("SerializeServerRPC", Pointers.SerializeServerRPC, Hooks::Protections::SerializeServerRPC));
		BaseHook::Add<Hooks::Protections::ReceiveServerMessage>(new DetourHook("ReceiveServerMessage", Pointers.ReceiveServerMessage, Hooks::Protections::ReceiveServerMessage));
		BaseHook::Add<Hooks::Protections::DeserializeServerMessage>(new DetourHook("DeserializeServerMessage", (void*)((__int64)GetModuleHandleA(0) + 0x2609f78), Hooks::Protections::DeserializeServerMessage));
		BaseHook::Add<Hooks::Protections::ReceiveArrayUpdate>(new DetourHook("ReceiveArrayUpdate", Pointers.ReceiveArrayUpdate, Hooks::Protections::ReceiveArrayUpdate));
		BaseHook::Add<Hooks::Protections::CreatePoolItem>(new DetourHook("CreatePoolItem", Pointers.CreatePoolItem, Hooks::Protections::CreatePoolItem));
		BaseHook::Add<Hooks::Protections::HandleCloneRemove>(new DetourHook("HandleCloneRemove", Pointers.HandleCloneRemove, Hooks::Protections::HandleCloneRemove));
		BaseHook::Add<Hooks::Protections::PackCloneCreate>(new DetourHook("PackCloneCreate", Pointers.PackCloneCreate, Hooks::Protections::PackCloneCreate));
		BaseHook::Add<Hooks::Protections::SetTreeErrored>(new DetourHook("SetTreeErrored", Pointers.SetTreeErrored, Hooks::Protections::SetTreeErrored));
		BaseHook::Add<Hooks::Protections::PhysicsHandleLassoAttachment>(new DetourHook("PhysicsHandleLassoAttachment", Pointers.PhysicsHandleLassoAttachment, Hooks::Protections::PhysicsHandleLassoAttachment));
		BaseHook::Add<Hooks::Protections::DecideConnectionMethod>(new DetourHook("DecideConnectionMethod", Pointers.DecideConnectionMethod, Hooks::Protections::DecideConnectionMethod));
		BaseHook::Add<Hooks::Protections::HandlePeerRelayPacket>(new DetourHook("HandlePeerRelayPacket", Pointers.HandlePeerRelayPacket, Hooks::Protections::HandlePeerRelayPacket));
		BaseHook::Add<Hooks::Protections::UnpackPacket>(new DetourHook("UnpackPacket", Pointers.UnpackPacket, Hooks::Protections::UnpackPacket));
		BaseHook::Add<Hooks::Protections::UpdateEndpointAddress>(new DetourHook("UpdateEndpointAddress", Pointers.UpdateEndpointAddress, Hooks::Protections::UpdateEndpointAddress));
		BaseHook::Add<Hooks::Protections::CanCreateNetworkObject>(new DetourHook("CanCreateNetworkObject", Pointers.CanCreateNetworkObject, Hooks::Protections::CanCreateNetworkObject));
		BaseHook::Add<Hooks::Protections::DetachCrashPatch>(new DetourHook("DetachCrashPatch", Pointers.DetachCrashPatch, Hooks::Protections::DetachCrashPatch));

		if (!BaseHook::EnableAll())
		{
			LOG(FATAL) << "Failed to apply initial hooks";
			return false;
		}

		auto code = m_MinHook.ApplyQueued();

		if (code == MH_OK)
		{
			LOG(INFO) << "All protection hooks applied successfully";
			return true;
		}
		else
		{
			LOG(FATAL) << "Failed to apply hooks: " << MH_StatusToString(code);
			return false;
		}
	}

	void Hooking::DestroyImpl()
	{
		BaseHook::DisableAll();
		m_MinHook.ApplyQueued();

		for (auto it : BaseHook::Hooks())
		{
			delete it;
		}
		BaseHook::Hooks().clear();
	}
}
