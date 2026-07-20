#include "core/commands/BoolCommand.hpp"
#include "core/hooking/DetourHook.hpp"
#include "game/backend/PlayerData.hpp"
#include "game/backend/Protections.hpp"
#include "game/backend/Self.hpp"
#include "game/hooks/Hooks.hpp"
#include "game/pointers/Pointers.hpp"
#include "game/rdr/Enums.hpp"

#include <network/CNetGamePlayer.hpp>
#include <network/netObject.hpp>
#include <network/rlGamerInfo.hpp>
#include <rage/datBitBuffer.hpp>


namespace
{
	bool IsVehicleType(NetObjType type)
	{
		switch (type)
		{
		case NetObjType::Automobile:
		case NetObjType::Bike:
		case NetObjType::Heli:
		case NetObjType::DraftVeh:
		case NetObjType::Boat: return true;
		}

		return false;
	}
}

namespace YimMenu::Features
{
	BoolCommand _LogEvents("logevents", "Log Network Events", "Log network events");
	BoolCommand _BlockExplosions("blockexplosions", "Block Explosion", "Blocks all explosion events", true);
	BoolCommand _BlockPtfx("blockptfx", "Block PTFX", "Blocks all particle effect events", true);
	BoolCommand _BlockClearTasks("blockclearpedtasks", "Block Clear Tasks", "Blocks all clear ped tasks events", true);
	BoolCommand _BlockScriptCommand("blockscriptcommand", "Block Remote Native Calls", "Blocks all remote native call events", true);
	BoolCommand _BlockFire("blockfire", "Block Fire", "Blocks fire events sent by other players", true);
	BoolCommand _BlockGiveControl("blockgivecontrol", "Block Give Control", "Blocks give control events from other players", false);
	BoolCommand _BlockRequestControl("blockrequestcontrol", "Block Request Control", "Blocks request control events from other players", false);
	BoolCommand _BlockStatReport("blockstatreport", "Block Stat Reports", "Blocks players from reporting your stats", false);
	BoolCommand _BlockKickVotes("blockkickvotes", "Block Kick Vote", "Blocks kick vote events targeting you", true);
	BoolCommand _BlockCashSpawn("blockcashspawn", "Block Cash Spawn", "Blocks cash spawn events from other players", true);
}

namespace YimMenu::Hooks
{
	static void LogScriptCommandEvent(Player sender, rage::datBitBuffer& buffer)
	{
		struct ScriptCommandEventData
		{
			bool Active;
			int NumParams;
			std::uint64_t Hash;
			std::uint32_t ScriptHash;
		} datas[7]{};

		std::uint32_t parameters[255]{};

		auto net_id      = buffer.Read<uint16_t>(13);
		auto count       = buffer.Read<int>(3);
		int total_params = 0;

		for (int i = 0; i < count; i++)
		{
			datas[i].Hash       = buffer.Read<uint64_t>(64);
			datas[i].NumParams  = buffer.Read<uint32_t>(5);
			datas[i].ScriptHash = buffer.Read<uint32_t>(32);
			total_params += datas[i].NumParams;
		}

		for (int i = 0; i < total_params; i++)
		{
			int size = 1;
			bool one = buffer.Read<bool>(1);
			if (!one)
				size = buffer.Read<int>(7);
			parameters[i] = buffer.Read<uint64_t>(size);
		}

		int global_param_access = 0;
		for (int i = 0; i < count; i++)
		{
			std::ostringstream data;
			data << HEX(datas[i].Hash) << "(";
			for (int j = 0; j < datas[i].NumParams; j++)
			{
				data << std::to_string(parameters[global_param_access]);
				global_param_access++;
				if (j != datas[i].NumParams - 1)
					data << ", ";
			}
			data << ");";
			LOG(WARNING) << sender.GetName() << " tried to execute " << data.str();
		}
	}

	void Protections::HandleNetGameEvent(rage::netEventMgr* eventMgr, CNetGamePlayer* sourcePlayer, CNetGamePlayer* targetPlayer, NetEventType type, int index, int handledBits, std::int16_t unk, rage::datBitBuffer* buffer)
	{
		rage::datBitBuffer new_buffer = *buffer;

		if (sourcePlayer && Player(sourcePlayer).IsValid() && Player(sourcePlayer).GetData().m_BlockNetEvents)
		{
			Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
			return;
		}

		if (Features::_LogEvents.GetState() && (int)type < g_NetEventsToString.size())
		{
			LOG(INFO) << "NETWORK_EVENT: " << g_NetEventsToString[(int)type] << " from " << sourcePlayer->GetName();
		}

		if (type == NetEventType::NETWORK_DESTROY_VEHICLE_LOCK_EVENT)
		{
			auto net_id = new_buffer.Read<uint16_t>(13);
			if (auto object = Pointers.GetNetObjectById(net_id))
			{
				if (!IsVehicleType((NetObjType)object->m_ObjectType))
				{
					LOG(WARNING) << "Blocked mismatched destroy vehicle lock event entity from " << sourcePlayer->GetName();
					Player(sourcePlayer).AddDetection(Detection::TRIED_CRASH_PLAYER);
					Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
					return;
				}
			}
		}

		if (type == NetEventType::EXPLOSION_EVENT && sourcePlayer)
		{
			if (Features::_BlockExplosions.GetState()
			    || (Player(sourcePlayer).IsValid() && Player(sourcePlayer).GetData().m_BlockExplosions))
			{
				LOG(WARNING) << "Blocked explosion from " << sourcePlayer->GetName();
				if (Player(sourcePlayer).IsValid() && Player(sourcePlayer).GetData().m_EventSpamLimit.Process() && !(Player(sourcePlayer).GetData().m_BlockIncomingSync || Player(sourcePlayer).GetData().m_BlockNetEvents))
				{
					Player(sourcePlayer).GetData().m_BlockIncomingSync = true;
					LOGF(WARNING, "Auto-blocking incoming sync from {} due to event spam", Player(sourcePlayer).GetName());
				}
				Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
				return;
			}
		}

		if (type == NetEventType::NETWORK_PTFX_EVENT && sourcePlayer)
		{
			if (Features::_BlockPtfx.GetState() || (Player(sourcePlayer).IsValid() && Player(sourcePlayer).GetData().m_BlockParticles))
			{
				LOG(WARNING) << "Blocked particle effects from " << sourcePlayer->GetName();
				Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
				return;
			}
		}

		if (type == NetEventType::NETWORK_CLEAR_PED_TASKS_EVENT && sourcePlayer && Features::_BlockClearTasks.GetState())
		{
			auto net_id = new_buffer.Read<uint16_t>(13);
			if (net_id == Self::GetPed().GetNetworkObjectId())
			{
				LOG(WARNING) << "Blocked clear ped tasks from " << sourcePlayer->GetName();
				Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
				return;
			}
		}

		if (type == NetEventType::SCRIPT_COMMAND_EVENT && sourcePlayer && Features::_BlockScriptCommand.GetState())
		{
			LogScriptCommandEvent(sourcePlayer, new_buffer);
			LOG(WARNING) << "Blocked remote native call from " << sourcePlayer->GetName();
			Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
			Player(sourcePlayer).AddDetection(Detection::MODDER_EVENTS);
			return;
		}

		if (type == NetEventType::GIVE_CONTROL_EVENT && sourcePlayer)
		{
			YimMenu::Protections::SetSyncingPlayer(sourcePlayer);
			if (Features::_BlockGiveControl.GetState())
			{
				LOG(WARNING) << "Blocked give control from " << sourcePlayer->GetName();
				Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
				return;
			}
		}

		if (type == NetEventType::FIRE_EVENT && sourcePlayer && Features::_BlockFire.GetState())
		{
			LOG(WARNING) << "Blocked fire event from " << sourcePlayer->GetName();
			Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
			return;
		}

		if (type == NetEventType::REQUEST_CONTROL_EVENT && sourcePlayer && Features::_BlockRequestControl.GetState())
		{
			LOG(WARNING) << "Blocked request control from " << sourcePlayer->GetName();
			Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
			return;
		}

		if (type == NetEventType::REPORT_CASH_SPAWN_EVENT && sourcePlayer && Features::_BlockCashSpawn.GetState())
		{
			LOG(WARNING) << "Blocked cash spawn event from " << sourcePlayer->GetName();
			Player(sourcePlayer).AddDetection(Detection::MODDER_EVENTS);
			Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
			return;
		}

		if (type == NetEventType::KICK_VOTES_EVENT && sourcePlayer && Features::_BlockKickVotes.GetState())
		{
			LOG(WARNING) << "Blocked kick vote from " << sourcePlayer->GetName();
			Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
			return;
		}

		if (type == NetEventType::PLAYER_CARD_STAT_EVENT && sourcePlayer && Features::_BlockStatReport.GetState())
		{
			LOG(WARNING) << "Blocked stat report from " << sourcePlayer->GetName();
			Pointers.SendEventAck(eventMgr, nullptr, sourcePlayer, targetPlayer, index, handledBits);
			return;
		}

		BaseHook::Get<Protections::HandleNetGameEvent, DetourHook<decltype(&Protections::HandleNetGameEvent)>>()->Original()(eventMgr, sourcePlayer, targetPlayer, type, index, handledBits, unk, buffer);
	}
}
