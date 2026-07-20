#include "core/commands/BoolCommand.hpp"
#include "core/frontend/Notifications.hpp"
#include "core/misc/RateLimiter.hpp"
#include "game/backend/FiberPool.hpp"
#include "game/backend/PlayerData.hpp"
#include "game/backend/Players.hpp"
#include "game/backend/Protections.hpp"
#include "game/backend/Self.hpp"
#include "game/hooks/Hooks.hpp"
#include "game/pointers/Pointers.hpp"
#include "game/rdr/Enums.hpp"
#include "game/rdr/Natives.hpp"
#include "game/rdr/Network.hpp"
#include "game/rdr/Nodes.hpp"
#include "game/rdr/data/PedModels.hpp"

#include <network/CNetGamePlayer.hpp>
#include <network/CNetworkScSession.hpp>
#include <network/netObject.hpp>
#include <network/rlGamerInfo.hpp>
#include <network/sync/CProjectBaseSyncDataNode.hpp>
#include <network/sync/animal/CAnimalCreationData.hpp>
#include <network/sync/animscene/CAnimSceneCreationData.hpp>
#include <network/sync/animscene/CAnimSceneInfrequentData.hpp>
#include <network/sync/object/CObjectCreationData.hpp>
#include <network/sync/ped/CPedAttachData.hpp>
#include <network/sync/ped/CPedCreationData.hpp>
#include <network/sync/ped/CPedTaskTreeData.hpp>
#include <network/sync/physical/CPhysicalAttachData.hpp>
#include <network/sync/pickup/CPickupCreationData.hpp>
#include <network/sync/player/CPlayerAppearanceData.hpp>
#include <network/sync/player/CPlayerCreationData.hpp>
#include <network/sync/player/CPlayerGameStateUncommonData.hpp>
#include <network/sync/projectile/CProjectileCreationData.hpp>
#include <network/sync/propset/CPropSetCreationData.hpp>
#include <network/sync/vehicle/CVehicleCreationData.hpp>
#include <network/sync/vehicle/CVehicleGadgetData.hpp>
#include <network/sync/vehicle/CVehicleProximityMigrationData.hpp>
#include <ped/CPed.hpp>
#include <rage/vector.hpp>
#include <unordered_set>
#include <network/CNetworkScSession.hpp>
#include <train/CTrainConfig.hpp>

#define BLOCK_CRASHES 1

namespace YimMenu::Features
{
	BoolCommand _LogClones("logclones", "Log Incoming Clones", "Log clone creates and clone syncs");
	BoolCommand _AllowRemoteTPs("allowremotetp", "Allow Remote Teleports", "Allow trusted players to remote teleport you!");

	BoolCommand _BlockSpectate("blockspectate", "Block Spectate", "Attempts to prevent modders from spectating you", true);
	BoolCommand _BlockSpectateSession("blockspectatesession", "Block Spectate for Session", "Attempts to prevent modders from spectating anyone", false);
	BoolCommand _BlockAttachments("blockattach", "Block Attachments", "Prevents modders from attaching objects and peds to you", true);
	BoolCommand _BlockVehicleFlooding("blockvehflood", "Block Vehicle Flooding", "Prevents modders from creating too many vehicles", true);
	BoolCommand _BlockPedFlooding("blockpedflood", "Block Ped Flooding", "Prevents modders from creating too many peds/animals", true);
	BoolCommand _BlockObjectFlooding("blockobjflood", "Block Object Flooding", "Prevents modders from creating too many objects", true);

	BoolCommand _BlockGhostPeds("blockghostpeds", "Block Ghost Peds", "Blocks creation of ghost peds that are seemingly created due to a game bug", true);
}

namespace
{
	using namespace YimMenu;

	static const std::unordered_set<uint32_t> g_CrashObjects = {0xD1641E60, 0x6927D266};
	static const std::unordered_set<uint32_t> g_FishModels   = {
        "A_C_Crawfish_01"_J,
        "A_C_FishBluegil_01_ms"_J,
        "A_C_FishBluegil_01_sm"_J,
        "A_C_FishBullHeadCat_01_ms"_J,
        "A_C_FishBullHeadCat_01_sm"_J,
        "A_C_FishChainPickerel_01_ms"_J,
        "A_C_FishChainPickerel_01_sm"_J,
        "A_C_FishChannelCatfish_01_lg"_J,
        "A_C_FishChannelCatfish_01_XL"_J,
        "A_C_FishLakeSturgeon_01_lg"_J,
        "A_C_FishLargeMouthBass_01_lg"_J,
        "A_C_FishLargeMouthBass_01_ms"_J,
        "A_C_FishLongNoseGar_01_lg"_J,
        "A_C_FishMuskie_01_lg"_J,
        "A_C_FishNorthernPike_01_lg"_J,
        "A_C_FishPerch_01_ms"_J,
        "A_C_FishPerch_01_sm"_J,
        "A_C_FishRainbowTrout_01_lg"_J,
        "A_C_FishRainbowTrout_01_ms"_J,
        "A_C_FishRedfinPickerel_01_ms"_J,
        "A_C_FishRedfinPickerel_01_sm"_J,
        "A_C_FishRockBass_01_ms"_J,
        "A_C_FishRockBass_01_sm"_J,
        "A_C_FishSalmonSockeye_01_lg"_J,
        "A_C_FishSalmonSockeye_01_ml"_J,
        "A_C_FishSalmonSockeye_01_ms"_J,
        "A_C_FishSmallMouthBass_01_lg"_J,
        "A_C_FishSmallMouthBass_01_ms"_J,
    };

	static const std::unordered_set<uint32_t> g_BirdModels = {
	    "a_c_prairiechicken_01"_J,
	    "a_c_cormorant_01"_J,
	    "a_c_crow_01"_J,
	    "a_c_duck_01"_J,
	    "a_c_eagle_01"_J,
	    "a_c_goosecanada_01"_J,
	    "a_c_hawk_01"_J,
	    "a_c_owl_01"_J,
	    "a_c_pelican_01"_J,
	    "a_c_pigeon"_J,
	    "a_c_raven_01"_J,
	    "a_c_cardinal_01"_J,
	    "a_c_seagull_01"_J,
	    "a_c_songbird_01"_J,
	    "a_c_turkeywild_01"_J,
	    "a_c_turkey_01"_J,
	    "a_c_turkey_02"_J,
	    "a_c_vulture_01"_J,
	    "a_c_bluejay_01"_J,
	    "a_c_cedarwaxwing_01"_J,
	    "a_c_rooster_01"_J,
	    "mp_a_c_chicken_01"_J,
	    "a_c_chicken_01"_J,
	    "a_c_californiacondor_01"_J,
	    "a_c_cranewhooping_01"_J,
	    "a_c_egret_01"_J,
	    "a_c_heron_01"_J,
	    "a_c_loon_01"_J,
	    "a_c_oriole_01"_J,
	    "a_c_carolinaparakeet_01"_J,
	    "a_c_parrot_01"_J,
	    "a_c_pelican_01"_J,
	    "a_c_pheasant_01"_J,
	    "a_c_pigeon"_J,
	    "a_c_quail_01"_J,
	    "a_c_redfootedbooby_01"_J,
	    "a_c_robin_01"_J,
	    "a_c_roseatespoonbill_01"_J,
	    "a_c_seagull_01"_J,
	    "a_c_sparrow_01"_J,
	    "a_c_vulture_01"_J,
	    "a_c_woodpecker_01"_J,
	    "a_c_woodpecker_02"_J,
	};
	// Models confirmed to have no CAnimalModelInfo — null-deref at +0x510 in ApplyData.
	static const std::unordered_set<uint32_t> g_NoAnimalModelInfo = {
		// Bats
		0x28308168, // a_c_bat_01
		// Birds
		0x5E5A761C, // a_c_bluejay_01
		0x47E1D597, // a_c_californiacondor_01
		0x6A640A7B, // a_c_cardinal_01
		0x681E834B, // a_c_carolinaparakeet_01
		0xEE893817, // a_c_cedarwaxwing_01
		0x8506531D, // a_c_chicken_01
		0x846E8AF0, // a_c_cormorant_01
		0x05DF8F2C, // a_c_crow_01
		0xC42E08CB, // a_c_duck_01
		0x57027587, // a_c_eagle_01
		0x31952A0B, // a_c_egret_01
		0x2B1B02CA, // a_c_goosecanada_01
		0x80184D63, // a_c_hawk_01
		0x41462AB0, // a_c_heron_01
		0x17099D5E, // a_c_loon_01
		0xB25884A5, // a_c_oriole_01
		0xCCA5E0B0, // a_c_owl_01
		0x94DD14B8, // a_c_parrot_01
		0x4B751E5C, // a_c_pelican_01
		0x546B65F9, // a_c_pheasant_01
		0x06A20728, // a_c_pigeon
		0x7BF5C03E, // a_c_prairiechicken_01
		0x7D7ED3F4, // a_c_quail_01
		0xDDB5012B, // a_c_raven_01
		0xE42EE8E8, // a_c_redfootedbooby_01
		0xB7D8866C, // a_c_robin_01
		0x789C821E, // a_c_rooster_01
		0xBFD5C7DF, // a_c_roseatespoonbill_01
		0xF62ADA90, // a_c_seagull_01
		0x8E1B9425, // a_c_songbird_01
		0xC2B75D41, // a_c_sparrow_01
		0xE438917C, // a_c_turkey_01
		0xF61A353F, // a_c_turkey_02
		0x881F1C91, // a_c_turkeywild_01
		0x41D8593C, // a_c_vulture_01
		0x1E6ABEAD, // a_c_woodpecker_01
		0x2B7AD8CD, // a_c_woodpecker_02
		// Fish
		0x6F4C2A6C, // a_c_fishbluegil_01_ms
		0x81D4FAB9, // a_c_fishbluegil_01_sm
		0x29F1CB9D, // a_c_fishbullheadcat_01_ms
		0x5905A300, // a_c_fishbullheadcat_01_sm
		0xB97D1BFD, // a_c_fishchainpickerel_01_ms
		0x0FBEB3FF, // a_c_fishchainpickerel_01_sm
		0x5BAEE06E, // a_c_fishchannelcatfish_01_lg
		0x876CAA75, // a_c_fishchannelcatfish_01_xl
		0xEE111F34, // a_c_fishlakesturgeon_01_lg
		0x1BA2A2E8, // a_c_fishlargemouthbass_01_lg
		0x0750FD65, // a_c_fishlargemouthbass_01_ms
		0xD5931B3F, // a_c_fishlongnosegar_01_lg
		0xA3660A8D, // a_c_fishmuskie_01_lg
		0x298C8600, // a_c_fishnorthernpike_01_lg
		0xE50B98F0, // a_c_fishperch_01_ms
		0x2A1C1C20, // a_c_fishperch_01_sm
		0x080814B2, // a_c_fishrainbowtrout_01_lg
		0x1D373E24, // a_c_fishrainbowtrout_01_ms
		0xF1813D52, // a_c_fishredfinpickerel_01_ms
		0x1E9790B6, // a_c_fishredfinpickerel_01_sm
		0x89E3C580, // a_c_fishrockbass_01_ms
		0x00173415, // a_c_fishrockbass_01_sm
		0x206B229A, // a_c_fishsalmonsockeye_01_lg
		0x657C2DBF, // a_c_fishsalmonsockeye_01_ml
		0x027C67C1, // a_c_fishsalmonsockeye_01_ms
		0x8FACF62D, // a_c_fishsmallmouthbass_01_lg
		0x6EE63594, // a_c_fishsmallmouthbass_01_ms
		// Snakes
		0x207D15FA, // a_c_snake_01
		0xA001C8EC, // a_c_snake_pelt_01
		0x3276FDB9, // a_c_snakeblacktailrattle_01
		0x8587FD0F, // a_c_snakeblacktailrattle_pelt_01
		0x57456DF5, // a_c_snakeferdelance_01
		0x2C201567, // a_c_snakeferdelance_pelt_01
		0x97D56B7E, // a_c_snakeredboa10ft_01
		0x9547268E, // a_c_snakeredboa_01
		0x47B7B713, // a_c_snakeredboa_pelt_01
		0xF24F3CA3, // a_c_snakewater_01
		0xF887B8E8, // a_c_snakewater_pelt_01
		// Reptiles
		0x1B439EDF, // a_c_gilamonster_01
		0x917D4CD7, // a_c_iguana_01
		0xDCA6ADCB, // a_c_iguanadesert_01
		// Amphibians
		0xC884C578, // a_c_frogbull_01
		0x598F9219, // a_c_toad_01
		// Marine
		0x868D0356, // a_c_crab_01
		0x96E9E689, // a_c_crawfish_01
		0xCDE2619F, // a_c_sharkhammerhead_01
		0x06C3F072, // a_c_sharktiger
		0xA97D7D0C, // a_c_turtlesea_01
		0xE7B286BA, // a_c_turtlesnapping_01
	};

	static const std::unordered_set<uint32_t> g_CageModels        = {0x99C0CFCF, 0xF3D580D3, 0xEE8254F6, 0xC2D200FE, "wagonCircus01x"_J};
	static const std::unordered_set<uint32_t> g_ValidPlayerModels = {"mp_male"_J, "mp_female"_J};

	static const std::unordered_set<uint32_t> g_BlacklistedAnimScenes = {"script@beat@town@peepingtom@spankscene"_J, "script@story@sal1@ig@sal1_18_lenny_on_lenny@sal1_18_lenny_on_lenny"_J, "script@vignette@dutch_33@player_karen@dance"_J, "script@vignette@beecher@abigail_6@action_enter"_J};

	inline bool IsValidPlayerModel(rage::joaat_t model)
	{
		return g_ValidPlayerModels.contains(model);
	}

	inline void CheckPlayerModel(YimMenu::Player player, uint32_t model)
	{
		if (!player)
			return;

		if (!IsValidPlayerModel(model))
			player.AddDetection(Detection::INVALID_PLAYER_MODEL);
	}

	inline YimMenu::Player GetObjectCreator(rage::netObject* object)
	{
		if (!object)
			return nullptr;

		for (auto& [idx, player] : Players::GetPlayers())
		{
			if ((*Pointers.ScSession)->m_SessionMultiplayer->GetPlayerByIndex(idx)->m_SessionPeer->m_Identifier.m_AccountId == object->m_Guid.GetAccountId())
			{
				return player;
			}
		}

		return nullptr;
	}

	inline void SyncBlocked(std::string crash, YimMenu::Player source = Protections::GetSyncingPlayer())
	{
		if (source)
		{
			LOGF(WARNING, "Blocked {} from {}", crash, source.GetName());
			auto name = source.GetName();
			Notifications::Show("Protections", std::format("Blocked {} from {}", crash, name), NotificationType::Warning);
		}
	}

	inline void DeleteSyncObject(std::uint16_t object)
	{
		if (object == -1)
			return;

		Network::ForceRemoveNetworkEntity(object, -1, false);
	}

	inline void DeleteSyncObjectLater(std::uint16_t object)
	{
		FiberPool::Push([object] {
			if (object == -1)
				return;

			Network::ForceRemoveNetworkEntity(object, -1, true);
		});
	}

	// note that object can be nullptr here if it hasn't been created yet (i.e. in the creation queue)
	bool ShouldBlockNode(CProjectBaseSyncDataNode* node, SyncNodeId id, NetObjType type, rage::netObject* object)
	{
		switch (id)
		{
		case "CPedCreationNode"_J:
		{
			auto& data = node->GetData<CPedCreationData>();
			if (data.m_ModelHash && Pointers.GetModelInfo(data.m_ModelHash, nullptr) == nullptr)
			{
				LOGF(SYNC, WARNING, "Blocking invalid ped creation model 0x{:X} from {}", data.m_ModelHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("mismatched ped model crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				data.m_ModelHash = "MP_MALE"_J;
				data.m_BannedPed = true; // blocking this seems difficult
				return true;
			}

			// Ped flood — modder mass-spawning scripted peds (pop type 8 = tool),
			// same population type the vehicle flood guard keys on
			if (data.m_PopulationType == 8 && Features::_BlockPedFlooding.GetState()
			    && Protections::GetSyncingPlayer() && Protections::GetSyncingPlayer().GetData().m_PedFloodLimit.Process())
			{
				SyncBlocked("ped flood");
				Protections::GetSyncingPlayer().AddDetection(Detection::MODDER_EVENTS);
				return true;
			}
			break;
		}
		case "CAnimalCreationNode"_J:
		{
			auto& data = node->GetData<CAnimalCreationData>();
			// Out-of-bounds population type (e.g. 0x7FF6) indexes past the pop-type
			// table and crashes the task system — valid RAGE pop types are small
			if (data.m_PopulationType > 13)
			{
				LOGF(SYNC, WARNING, "Blocking animal creation with OOB population type 0x{:X} from {}", data.m_PopulationType, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("animal population type OOB crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			if (data.m_ModelHash && Pointers.GetModelInfo(data.m_ModelHash, nullptr) == nullptr)
			{
				LOGF(SYNC, WARNING, "Blocking invalid animal creation model 0x{:X} from {}", data.m_ModelHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("mismatched animal model crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				data.m_ModelHash = "MP_MALE"_J;
				data.m_BannedPed = true; // blocking this seems difficult
				return true;
			}
			if (g_NoAnimalModelInfo.count(data.m_ModelHash) && data.m_PopulationType == 8)
			{
				LOGF(SYNC, WARNING, "Blocking NoCAnimalModelInfo model 0x{:X} from {}", data.m_ModelHash, data.m_PopulationType, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("animal entity model crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			if (data.m_PopulationType == 10 && Features::_BlockGhostPeds.GetState())
			{
				// block ghost peds
				if (object)
					DeleteSyncObject(object->m_ObjectId);
				return true;
			}

			if (data.m_PopulationType == 8 && Features::_BlockPedFlooding.GetState()
			    && Protections::GetSyncingPlayer() && Protections::GetSyncingPlayer().GetData().m_AnimalFloodLimit.Process())
			{
				SyncBlocked("animal flood");
				Protections::GetSyncingPlayer().AddDetection(Detection::MODDER_EVENTS);
				return true;
			}
			break;
		}
		case "CObjectCreationNode"_J:
		{
			auto& data = node->GetData<CObjectCreationData>();
			if (g_CrashObjects.count(data.m_ModelHash))
			{
				LOGF(SYNC, WARNING, "Blocking crash object creation model 0x{:X} from {}", data.m_ModelHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("invalid object crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			if (data.m_ModelHash && Pointers.GetModelInfo(data.m_ModelHash, nullptr) == nullptr)
			{
				LOGF(SYNC, WARNING, "Blocking invalid object creation model 0x{:X} from {}", data.m_ModelHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("mismatched object model crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			if (g_CageModels.count(data.m_ModelHash))
			{
				if (object)
					DeleteSyncObject(object->m_ObjectId);
				SyncBlocked("cage spawn", GetObjectCreator(object));
				return true;
			}

			// Object flood — modder mass-spawning props. Objects carry no
			// population type, so this rate-limits every valid object creation
			// with a generous threshold to avoid tripping on normal prop streaming
			if (Features::_BlockObjectFlooding.GetState()
			    && Protections::GetSyncingPlayer() && Protections::GetSyncingPlayer().GetData().m_ObjectFloodLimit.Process())
			{
				SyncBlocked("object flood");
				Protections::GetSyncingPlayer().AddDetection(Detection::MODDER_EVENTS);
				if (object)
					DeleteSyncObject(object->m_ObjectId);
				return true;
			}

			break;
		}
		case "CPlayerAppearanceNode"_J:
		{
			auto& data = node->GetData<CPlayerAppearanceData>();
			if (data.m_ModelHash && !IsValidPlayerModel(data.m_ModelHash))
			{
				LOGF(SYNC, WARNING, "Blocking invalid player appearance model 0x{:X} from {}", data.m_ModelHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("mismatched player model crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}

			if (data.m_ModelHash && (g_FishModels.count(data.m_ModelHash) || g_BirdModels.count(data.m_ModelHash)))
			{
				LOGF(SYNC, WARNING, "Blocking {} from using animal model 0x{:X} to prevent task crashes", Protections::GetSyncingPlayer().GetName(), data.m_ModelHash);
				SyncBlocked("animal player model crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}

			CheckPlayerModel(Protections::GetSyncingPlayer().GetHandle(), data.m_ModelHash);

			break;
		}
		case "CVehicleCreationNode"_J:
		{
			auto& data = node->GetData<CVehicleCreationData>();
			if (data.m_ModelHash && Pointers.GetModelInfo(data.m_ModelHash, nullptr) == nullptr)
			{
				LOGF(SYNC, WARNING, "Blocking invalid vehicle creation model 0x{:X} from {}", data.m_ModelHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("mismatched vehicle model crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}

			// Cage wagons (e.g. circus wagon) are spawned as vehicles to trap the
			// player, so the object-node cage check never sees them
			if (g_CageModels.count(data.m_ModelHash))
			{
				if (object)
					DeleteSyncObject(object->m_ObjectId);
				SyncBlocked("cage spawn", GetObjectCreator(object));
				return true;
			}

			if (data.m_PopulationType == 8 && Features::_BlockVehicleFlooding.GetState())
			{
				bool isLargeVehicle = data.m_ModelHash == "SHIP_GUAMA02"_J
					|| data.m_ModelHash == "ship_nbdGuama"_J
					|| data.m_ModelHash == "TRAIN_PSYCHOTRAIN"_J;

				if (isLargeVehicle && Protections::GetSyncingPlayer().GetData().m_LargeVehicleFloodLimit.Process())
				{
					SyncBlocked("large vehicle flood");
					Protections::GetSyncingPlayer().AddDetection(Detection::MODDER_EVENTS);
					return true;
				}

				if (Protections::GetSyncingPlayer().GetData().m_VehicleFloodLimit.Process())
				{
					SyncBlocked("vehicle flood");
					Protections::GetSyncingPlayer().AddDetection(Detection::MODDER_EVENTS);
					return true;
				}
			}

			break;
		}
		case "CPhysicalAttachNode"_J:
		{
			auto& data = node->GetData<CPhysicalAttachData>();
			// Self-attach: object attaches to itself creates circular reference → crash
			if (data.m_IsAttached && object && data.m_AttachObjectId == object->m_ObjectId)
			{
				LOGF(SYNC, WARNING, "Blocking self-attach on object {} from {}", object->m_ObjectId, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("self-attach crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				if (object)
					DeleteSyncObjectLater(object->m_ObjectId);
				return true;
			}
			if (auto local = Pointers.GetLocalPed(); local && local->m_NetObject)
			{
				if (data.m_IsAttached && data.m_AttachObjectId == local->m_NetObject->m_ObjectId && Features::_BlockAttachments.GetState())
				{
					SyncBlocked("attachment", GetObjectCreator(object));
					Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_ATTACH);
					if (object)
						DeleteSyncObject(object->m_ObjectId);
					return true;
				}

				// Reverse direction: attacker force-syncs OUR ped as attached to
				// their entity (cage). Here the synced object is our own ped and
				// m_AttachObjectId is the parent we're being glued to.
				if (data.m_IsAttached && object && object->m_ObjectId == local->m_NetObject->m_ObjectId && Features::_BlockAttachments.GetState())
				{
					SyncBlocked("cage attachment");
					Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_ATTACH);
					data.m_IsAttached = false;
					return true;
				}

				if (data.m_IsAttached && object && object->m_ObjectType == (uint16_t)NetObjType::Trailer)
				{
					SyncBlocked("physical trailer attachment crash");
					Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
					return true;
				}
			}
			break;
		}
		case "CVehicleGadgetNode"_J:
		{
			auto& data = node->GetData<CVehicleGadgetData>();
			if (data.m_NumGadgets > 2)
			{
				LOGF(SYNC, WARNING, "Blocking vehicle gadget with invalid count {} from {}", data.m_NumGadgets, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("vehicle gadget OOB crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			break;
		}
		case "CVehicleProximityMigrationNode"_J:
		{
			auto& data = node->GetData<CVehicleProximityMigrationData>();

			if (data.m_NumPassengers > 17)
			{
				LOGF(SYNC, WARNING, "Blocking vehicle migration with invalid passenger count {} from {}", data.m_NumPassengers, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("vehicle migration OOB crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}

			if (auto local = Pointers.GetLocalPed(); local && local->m_NetObject)
			{
				bool allowRemoteTp = Features::_AllowRemoteTPs.GetState();
				for (uint32_t i = 0; i < 17; i++)
				{
					if (data.m_PassengersActive[i] && data.m_PassengerObjectIds[i] == local->m_NetObject->m_ObjectId && !allowRemoteTp)
					{
						LOGF(SYNC, WARNING, "Blocking vehicle migration that's spuriously added us to the passenger list (seat={}) by {}", i, Protections::GetSyncingPlayer().GetName());
						SyncBlocked("remote teleport");
						Protections::GetSyncingPlayer().AddDetection(Detection::REMOTE_TELEPORT);
						if (object)
							DeleteSyncObject(object->m_ObjectId);
						return true;
					}
				}
			}
			break;
		}
		case "CPedTaskTreeNode"_J:
		{
			auto& data = node->GetData<CPedTaskTreeData>();
			int numTrees = data.GetNumTaskTrees();

			for (int i = 0; i < numTrees; i++)
			{
				if (data.m_Trees[i].m_NumTasks > 12)
				{
					LOGF(SYNC, WARNING, "Blocking out of bounds task count {} (tree={}) from {}", data.m_Trees[i].m_NumTasks, i, Protections::GetSyncingPlayer().GetName());
					SyncBlocked("task OOB crash");
					Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
					return true;
				}

				for (uint32_t j = 0; j < data.m_Trees[i].m_NumTasks; j++)
				{
					auto& task = data.m_Trees[i].m_Tasks[j];

					if (task.m_TaskType == 0xFFFFFFFF)
					{
						LOGF(SYNC, WARNING, "Blocking null task type (tree={}, task={}) from {}", i, j, Protections::GetSyncingPlayer().GetName());
						SyncBlocked("task fuzzer crash");
						Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
						return true;
					}

					if (task.m_TaskTreeType == 31)
					{
						LOGF(SYNC, WARNING, "Blocking invalid task tree type {} (tree={}, task={}) from {}", task.m_TaskTreeType, i, j, Protections::GetSyncingPlayer().GetName());
						SyncBlocked("task fuzzer crash");
						Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
						return true;
					}

					if (task.m_TaskTreeDepth > 20)
					{
						LOGF(SYNC, WARNING, "Blocking excessive task tree depth {} (tree={}, task={}) from {}", task.m_TaskTreeDepth, i, j, Protections::GetSyncingPlayer().GetName());
						SyncBlocked("task depth crash");
						Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
						return true;
					}
				}
			}
			break;
		}
		case "CPedAttachNode"_J:
		{
			auto& data = node->GetData<CPedAttachData>();
			if (auto local = Pointers.GetLocalPed(); local && local->m_NetObject)
			{
				if (data.m_IsAttached && data.m_AttachObjectId == local->m_NetObject->m_ObjectId && Features::_BlockAttachments.GetState())
				{
					SyncBlocked("ped attachment");
					Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_ATTACH);
					if (object && object->m_ObjectType != (int)NetObjType::Player)
					{
						LOGF(SYNC, WARNING, "Deleting ped object {} attached to our ped", object->m_ObjectId);
						DeleteSyncObject(object->m_ObjectId);
						return true;
					}
					else if (object)
					{
						LOGF(SYNC, WARNING, "Player {} has attached themselves to us. Pretending to delete our ped to force detach ourselves on their end", Protections::GetSyncingPlayer().GetName());
						Network::ForceRemoveNetworkEntity(Self::GetPed().GetNetworkObjectId(), -1, false, Protections::GetSyncingPlayer());
						data.m_IsAttached = false;
					}
					else
					{
						data.m_IsAttached = false;
						return true;
					}
				}

				// Reverse direction: attacker force-syncs OUR ped as attached to
				// their cage ped/entity (e.g. the looped Madam Nazar cage). The
				// synced object is our own ped, m_AttachObjectId is the cage parent.
				if (data.m_IsAttached && object && object->m_ObjectId == local->m_NetObject->m_ObjectId && Features::_BlockAttachments.GetState())
				{
					SyncBlocked("ped cage attachment");
					Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_ATTACH);
					data.m_IsAttached = false;
					return true;
				}

				if (data.m_IsAttached && object && object->m_ObjectType == (uint16_t)NetObjType::Trailer)
				{
					SyncBlocked("ped trailer attachment crash");
					Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
					return true;
				}
			}
			break;
		}
		case "CPropSetCreationNode"_J:
		{
			auto& data = node->GetData<CPropSetCreationData>();
			if (data.m_Hash == "pg_veh_privatedining01x_med"_J || data.m_Hash == 0x3701844F || data.m_Type == -1
			    || g_ValidPlayerModels.count(data.m_Hash) || g_FishModels.count(data.m_Hash) || g_BirdModels.count(data.m_Hash))
			{
				LOGF(SYNC, WARNING, "Blocking invalid propset model 0x{:X} from {}", data.m_Hash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("invalid propset crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			break;
		}
		case "CPlayerCreationNode"_J:
		{
			auto& data = node->GetData<CPlayerCreationData>();
			if (!IsValidPlayerModel(data.m_Hash))
			{
				LOGF(SYNC, WARNING, "Blocking invalid player creation model 0x{:X} from {}", data.m_Hash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("invalid player creation crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				// fix the crash instead of rejecting sync
				data.m_Hash = "MP_MALE"_J;
			}
			break;
		}
		case "CProjectileCreationNode"_J:
		{
			auto& data = node->GetData<CProjectileCreationData>();
			if (!WEAPON::IS_WEAPON_VALID(data.m_WeaponHash))
			{
				LOGF(SYNC, WARNING, "Blocking projectile with unknown weapon hash 0x{:X} from {}", data.m_WeaponHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("invalid projectile weapon crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			if (data.m_AmmoHash && !WEAPON::_IS_AMMO_VALID(data.m_AmmoHash))
			{
				LOGF(SYNC, WARNING, "Blocking projectile with invalid ammo hash 0x{:X} from {}", data.m_AmmoHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("invalid projectile ammo crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			break;
		}
		case "CPlayerGameStateUncommonNode"_J:
		{
			auto& data = node->GetData<CPlayerGameStateUncommonData>();
			if (data.m_IsSpectating && !data.m_IsSpectatingStaticPos)
			{
				auto object = Pointers.GetNetObjectById(data.m_SpectatorId);
				if (object && ((NetObjType)object->m_ObjectType) == NetObjType::Player)
				{
					if (Protections::GetSyncingPlayer())
					{
						auto old_spectator = Protections::GetSyncingPlayer().GetData().m_SpectatingPlayer;
						Protections::GetSyncingPlayer().GetData().m_SpectatingPlayer = object->m_OwnerId;

						if (old_spectator != Protections::GetSyncingPlayer().GetData().m_SpectatingPlayer)
						{
							bool spectating_local = Protections::GetSyncingPlayer().GetData().m_SpectatingPlayer == Self::GetPlayer();
							if (spectating_local)
							{
								Notifications::Show("Protections",
								    std::format("{} is spectating you", Protections::GetSyncingPlayer().GetName()),
								    NotificationType::Warning);
							}

							if (Features::_BlockSpectate.GetState()
							    && (spectating_local || Features::_BlockSpectateSession.GetState())
							    && Protections::GetSyncingPlayer().GetData().m_SpectatingPlayer != Protections::GetSyncingPlayer())
							{
								Network::ForceRemoveNetworkEntity(
								    Protections::GetSyncingPlayer().GetData().m_SpectatingPlayer.GetPed().GetNetworkObjectId(),
								    -1,
								    false,
								    Protections::GetSyncingPlayer());
							}
						}

						Protections::GetSyncingPlayer().AddDetection(Detection::USED_SPECTATE);
					}
				}
				else
				{
					if (Protections::GetSyncingPlayer())
						Protections::GetSyncingPlayer().GetData().m_SpectatingPlayer = nullptr;
				}
			}
			else
			{
				if (Protections::GetSyncingPlayer())
					Protections::GetSyncingPlayer().GetData().m_SpectatingPlayer = nullptr;
			}
			break;
		}
		case "CPickupCreationNode"_J:
		{
			auto& data = node->GetData<CPickupCreationData>();

			if (data.m_PickupHash == 0xFFFFFFFF && data.m_ModelHash == 0)
				break;

			if (!OBJECT::_IS_PICKUP_TYPE_VALID(data.m_PickupHash))
			{
				LOGF(SYNC, WARNING, "Blocking pickup with invalid type 0x{:X} (model 0x{:X}) from {}", data.m_PickupHash, data.m_ModelHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("invalid pickup type crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}

			if (data.m_ModelHash != 0 && Pointers.GetModelInfo(data.m_ModelHash, nullptr) == nullptr)
			{
				LOGF(SYNC, WARNING, "Blocking pickup with unknown model 0x{:X} from {}", data.m_ModelHash, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("pickup model mismatch crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			break;
		}
		case "Node_14359d660"_J:
		{
			auto data = (std::uint64_t)&node->GetData<char>();
			int count = *(int*)(data + 36);
			if (count < 0 || count > 32)
			{
				LOGF(SYNC, WARNING, "Blocking wanted data with invalid count {} from {}", count, Protections::GetSyncingPlayer().GetName());
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				return true;
			}
			for (int i = 0; i < count; i++)
			{
				if (*(int*)(data + 36ULL * i + 72ULL) < *(int*)(data + 36ULL * i + 64ULL))
				{
					LOGF(SYNC, WARNING, "Blocking wanted data array out of bounds range ({} < {}) from {}", *(int*)(data + 36ULL * i + 72ULL), *(int*)(data + 36ULL * i + 64ULL), Protections::GetSyncingPlayer().GetName());
					Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
					return true;
				}
			}
			break;
		}
		case "CTrainGameStateUncommonNode"_J:
		{
			auto data = (std::uint64_t)&node->GetData<char>();
			if (Pointers.TrainConfigs && *(unsigned char*)(data + 12) >= Pointers.TrainConfigs->m_TrainConfigs.size())
			{
				LOGF(SYNC, WARNING, "Blocking CTrainGameStateUncommonNode out of bounds train config ({} >= {}) from {}", *(unsigned char*)(data + 12), Pointers.TrainConfigs->m_TrainConfigs.size(), Protections::GetSyncingPlayer().GetName());
				SyncBlocked("out of bounds train config index crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				if (object)
					DeleteSyncObjectLater(object->m_ObjectId);
				return true;
			}
			break;
		}
		case "CAnimSceneCreationNode"_J:
		{
			auto& data = node->GetData<CAnimSceneCreationData>();
			if (g_BlacklistedAnimScenes.contains(data.m_AnimDict))
			{
				LOGF(SYNC, WARNING, "Blocking animscene 0x{:X} from {} since it's in the blacklist", data.m_AnimDict, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("bad anim scene", GetObjectCreator(object));
				if (object)
					DeleteSyncObject(object->m_ObjectId);
				return true;
			}
			break;
		}
		case "CAnimSceneInfrequentNode"_J:
		{
			auto& data = node->GetData<CAnimSceneInfrequentData>();
			if (data.m_NumEntities > 32 || data.m_NumDoors > 5 || data.m_NumVariables > 32 || data.m_NumPlaybackLists > 9)
			{
				LOGF(SYNC, WARNING, "Blocking anim scene with OOB counts (entities={}, doors={}, vars={}, playlists={}) from {}",
					data.m_NumEntities, data.m_NumDoors, data.m_NumVariables, data.m_NumPlaybackLists, Protections::GetSyncingPlayer().GetName());
				SyncBlocked("anim scene OOB crash");
				Protections::GetSyncingPlayer().AddDetection(Detection::TRIED_CRASH_PLAYER);
				if (object)
					DeleteSyncObjectLater(object->m_ObjectId);
				return true;
			}
			break;
		}
		}

		return false;
	}

	bool SyncNodeVisitor(CProjectBaseSyncDataNode* node, NetObjType type, rage::netObject* object)
	{
		if (node->IsParentNode())
		{
			for (auto child = node->m_FirstChild; child; child = child->m_NextSibling)
			{
				if (SyncNodeVisitor(reinterpret_cast<CProjectBaseSyncDataNode*>(child), type, object))
					return true;
			}
		}
		else if (node->IsDataNode())
		{
			if (!node->IsActive())
				return false;

			if (YimMenu::Features::_LogClones.GetState())
				YimMenu::Hooks::Protections::LogSyncNode(node, Nodes::Find((uint64_t)node), type, object, Protections::GetSyncingPlayer());
			return ShouldBlockNode(node, Nodes::Find((uint64_t)node), type, object);
		}

		return false;
	}
}

namespace YimMenu::Hooks::Protections
{
	bool ShouldBlockSync(rage::netSyncTree* tree, NetObjType type, rage::netObject* object)
	{
		Nodes::Init();

		if (g_Running && SyncNodeVisitor(reinterpret_cast<CProjectBaseSyncDataNode*>(tree->m_NextSyncNode), type, object))
		{
			return true;
		}

		return false;
	}
}
