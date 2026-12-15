/*

	CREATED BY PACKJC
	https://github.com/PackJC/gebsfish
	https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
	https://discord.com/invite/G8uSGZ8yyf
	Contributions welcome via github

*/

class CfgNonAIVehicles {
	class StaticObject;
};

class CfgPatches {
	class gebsTackleCfgPatches {
		//Never Use same name for patch, because conflict message.
		// The patches defining each vanilla parent, so they always load first.
		requiredAddons[] = {
		"DZ_Data",
		"DZ_Scripts",
		"DZ_Gear_Consumables",  // Jig
		"DZ_Gear_Food",         // Worm
		"DZ_Gear_Drinks"        // WaterBottle
		};
	};
};
class cfgVehicles {
	//Instantiate Needed Classes
	class Jig;
	class Worm;
	class Edible_Base;
	class WaterBottle;
	class Container_Base;
	class Inventory_Base;

	/*

		CONTAINERS

	*/
	class geb_Tackle_Base: Container_Base {
		// Deck-mountable on the jon boat (see data/vehicles/config.cpp).
		// ...and the Fishing Locker's two tackle spots (data/locker/config.cpp).
		inventorySlot[] = {"GebBoatDeck1", "GebBoatDeck2", "GebLockerTackle1", "GebLockerTackle2"};
		// Hidden (1), not just a base (0): until 3.3.2 this class was itself a
		// spawnable box, so a stored one keeps loading until the next wipe. Every
		// color sets its own scope 2; the XML generators list colors only.
		scope = 1;
		displayName = "Tackle Base";
		descriptionShort = "Tackle Base Class";
		model = "\gebsfish\data\tackle\largetackle.p3d";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_red_co.paa"};
		hiddenSelections[] = {"Camo"};
		rotationFlags = 8;
		weight = 4500;  // the Plano 737 it is modeled on (54 x 30 x 30 cm) weighs about 4.5 kg empty
		itemSize[] = {3,2};
		// Cargo grid bumped from {9,1} to {9,3} so the 2x2
		// geb_FishingRodRepairKit fits alongside lures and bait. 27 slots
		// total, plenty of room for a full tackle loadout (lures, hooks,
		// knives, gloves, repair kit, bait jars).
		itemsCargoSize[] = {9,3};
		canBeDigged = 1;
		absorbency = 0;
		isMeleeWeapon = 1;
		allowOwnedCargoManipulation = 1;
		randomQuantity = 2;
		// Kit ids: 5 = DuctTape, 8 = EpoxyPutty (vanilla's hard cases use
		// epoxy). 2 is the SewingKit, which was here by mistake.
		repairableWithKits[] = {5,8};
		repairCosts[] = {30,25};
		lootTag[] = {"Hunting","Work","Camping"};
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 80;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\largetackle.rvmat"}},
						{0.7,{"gebsfish\data\tackle\largetackle.rvmat"}},
						{0.5,{"gebsfish\data\tackle\largetackle_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\largetackle_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\largetackle_destruct.rvmat"}}
					};
				};
			};
		};
		class AnimEvents {
			class SoundWeapon {
				class pickUpItem_Light {
					soundSet = "pickUpCourierBag_Light_SoundSet";
					id = 796;
				};
				class pickUpItem {
					soundSet = "pickUpCourierBag_SoundSet";
					id = 797;
				};
			};
		};
	};
	class geb_RedTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_redtackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_red_co.paa"};
	};
	class geb_YellowTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_yellowtackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] ={"\gebsfish\data\tackle\largetackle_yellow_co.paa"};
	};
	class geb_BlueTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_bluetackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_blue_co.paa"};
	};
	class geb_OrangeTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_orangetackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_orange_co.paa"};
	};
	class geb_BrownTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_browntackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_brown_co.paa"};
	};
	class geb_PurpleTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_purpletackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_purple_co.paa"};
	};
	class geb_PinkTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_pinktackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_pink_co.paa"};
	};
	class geb_LimeTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_limetackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_lime_co.paa"};
	};
	class geb_LightBlueTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_lightbluetackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_lightblue_co.paa"};
	};
	class geb_GreenTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_greentackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_green_co.paa"};
	};
	class geb_CamoTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_camotackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_camo_co.paa"};
	};
	class geb_DesertCamoTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_desertcamotackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_desertcamo_co.paa"};
	};
	class geb_SnowCamoTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_snowcamotackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_snowcamo_co.paa"};
	};
	class geb_PinkCamoTackle: geb_Tackle_Base {
		scope = 2;
		displayName = "$STR_tools_pinkcamotackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\largetackle_pinkcamo_co.paa"};
	};
	// The four "Fun" boxes were the Yellow, Red, Purple and Green Tackle Box
	// under a second class name until 4.0.0. These hidden aliases (scope 1:
	// never spawned or listed, but a stored one still loads) keep the boxes
	// already on a server, with everything in them, until the next wipe;
	// remove them then. Only boxes inside something (a tent, a container, a
	// vehicle, a jon boat deck, an inventory) are saved again: the world save
	// skips a loose item with no Central Economy profile, which a scope 1
	// class can't have, so one lying on the ground is gone after the second
	// restart (Cole: accepted). The XML generators leave them out.
	class geb_FunYellowTackle: geb_YellowTackle {
		scope = 1;
	};
	class geb_FunRedTackle: geb_RedTackle {
		scope = 1;
	};
	class geb_FunPurpleTackle: geb_PurpleTackle {
		scope = 1;
	};
	class geb_FunGreenTackle: geb_GreenTackle {
		scope = 1;
	};
	class geb_SmallTackle: Container_Base {
		// Deck-mountable on the jon boat (see data/vehicles/config.cpp).
		// ...and the Fishing Locker's two tackle spots (data/locker/config.cpp).
		inventorySlot[] = {"GebBoatDeck1", "GebBoatDeck2", "GebLockerTackle1", "GebLockerTackle2"};
		scope = 2;
		displayName = "$STR_tools_smalltackle";
		descriptionShort = "$STR_tools_smalltackle_desc";
		model = "\gebsfish\data\tackle\smalltackle.p3d";
		rotationFlags = 17;
		weight = 110;  // a two-latch utility box this size (19 x 10 x 4.5 cm) weighs about 110 g
		itemSize[] = {2,1};
		// Cargo grid bumped from {6,1} to {6,2} so the 2x2
		// geb_FishingRodRepairKit can fit. 12 slots total, room for a
		// minimal loadout (a few lures, hooks, a knife, the repair kit).
		itemsCargoSize[] = {6,2};
		allowOwnedCargoManipulation = 1;
		randomQuantity = 2;
		canBeDigged = 1;
		repairableWithKits[] = {5,8};  // duct tape or epoxy -- same as tackle boxes
		repairCosts[] = {30,25};
		isMeleeWeapon = 1;
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 80;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\smalltackle.rvmat"}},
						{0.7,{"gebsfish\data\tackle\smalltackle.rvmat"}},
						{0.5,{"gebsfish\data\tackle\smalltackle_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\smalltackle_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\smalltackle_destruct.rvmat"}}
					};
				};
			};
		};
		class AnimEvents {
			class SoundWeapon {
				class pickUpItem_Light {
					soundSet = "pickUpCourierBag_Light_SoundSet";
					id = 796;
				};
				class pickUpItem {
					soundSet = "pickUpCourierBag_SoundSet";
					id = 797;
				};
			};
		};
	};
	/*
		geb_Cooler_base (and its color coolers) -- config side of the cooler system.

		The script half lives elsewhere; this block is only the container
		framework (cargo, weight, durability, repair, melee, anim sounds):
		  - decay pause: modded Edible_Base hook in
		    scripts/4_world/entities/itembase/edible_base/geb_ediblebase.c
		    (walks the parent chain, so bagged fillets inside still count)
		  - cargo filtering: geb_Cooler_base : geb_FilteredContainerBase in
		    scripts/4_world/entities/itembase/gear/containers/containers.c
	*/
	class geb_Cooler_base: Container_Base {
		// Deck-mountable on the jon boat (see data/vehicles/config.cpp).
		// ...and the Fishing Locker's cooler spot (data/locker/config.cpp).
		inventorySlot[] = {"GebBoatDeck1", "GebBoatDeck2", "GebLockerCooler"};
		scope = 0;  // base class stays non-spawnable; the color variants below are scope = 2
		displayName = "$STR_tools_cooler";
		descriptionShort = "$STR_tools_cooler_desc";
		model = "\gebsfish\data\tackle\cooler.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_blue_co.paa"};  // base default; each color variant overrides this
		rotationFlags = 8;
		weight = 1200;  // about what a 12-16 quart hard cooler weighs empty
		itemSize[] = {4,3};
		itemsCargoSize[] = {6,4};  // 24 slots -- generous fillet storage
		// Insulation. When the cooler isn't the root item (carried, or inside a
		// tent or vehicle), vanilla's ambient drift also works on its contents
		// between chilling ticks; that drift multiplies this coefficient down
		// the item tree, so 0.1 = contents warm ten times slower.
		varHeatPermeabilityCoef = 0.1;
		allowOwnedCargoManipulation = 1;
		randomQuantity = 2;
		canBeDigged = 1;
		repairableWithKits[] = {5,8};  // duct tape or epoxy -- same as tackle boxes
		repairCosts[] = {30,25};
		isMeleeWeapon = 1;
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 150;  // sturdier than tackle (80) since coolers are usually hard plastic
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\cooler.rvmat"}},
						{0.7,{"gebsfish\data\tackle\cooler.rvmat"}},
						{0.5,{"gebsfish\data\tackle\cooler_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\cooler_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\cooler_destruct.rvmat"}}
					};
				};
			};
		};
		class AnimEvents {
			class SoundWeapon {
				class pickUpItem_Light {
					soundSet = "pickUpCourierBag_Light_SoundSet";
					id = 796;
				};
				class pickUpItem {
					soundSet = "pickUpCourierBag_SoundSet";
					id = 797;
				};
			};
		};
	};
	// Color variants mirroring the geb_*Tackle palette. Each one only changes
	// scope (so it spawns), displayName (stringtable key per color), and the
	// hidden-selection texture path. Everything else inherits from
	// geb_Cooler_base -- including the cargo filter on the script side
	// (containers.c geb_Cooler_base) since DayZ falls back to the config
	// parent's script class when a derived class doesn't define its own.
	class geb_RedCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_redcooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_red_co.paa"};
	};
	class geb_YellowCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_yellowcooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_yellow_co.paa"};
	};
	class geb_BlueCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_bluecooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_blue_co.paa"};
	};
	class geb_OrangeCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_orangecooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_orange_co.paa"};
	};
	class geb_BrownCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_browncooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_brown_co.paa"};
	};
	class geb_PurpleCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_purplecooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_purple_co.paa"};
	};
	class geb_PinkCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_pinkcooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_pink_co.paa"};
	};
	class geb_LimeCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_limecooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_lime_co.paa"};
	};
	class geb_LightBlueCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_lightbluecooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_lightblue_co.paa"};
	};
	class geb_GreenCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_greencooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_green_co.paa"};
	};
	class geb_CamoCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_camocooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_camo_co.paa"};
	};
	class geb_DesertCamoCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_desertcamocooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_desertcamo_co.paa"};
	};
	class geb_SnowCamoCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_snowcamocooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_snowcamo_co.paa"};
	};
	class geb_PinkCamoCooler: geb_Cooler_base {
		scope = 2;
		displayName = "$STR_tools_pinkcamocooler";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\cooler_pinkcamo_co.paa"};
	};

	class geb_WormContainer: Container_Base {
		scope = 2;
		displayName = "$STR_tools_wormcontainer";
		descriptionShort = "$STR_tools_wormcontainer_desc";
		model = "\gebsfish\data\tackle\wormcontainer.p3d";
		// The Fishing Locker's bait spot (data/locker/config.cpp).
		inventorySlot[] = {"GebLockerBait"};
		weight = 140;
		itemSize[] = {2,2};
		itemsCargoSize[] = {3,2};
		allowOwnedCargoManipulation = 1;
		randomQuantity = 2;
		canBeDigged = 1;
		repairableWithKits[] = {5,8};  // duct tape or epoxy -- same as tackle boxes
		repairCosts[] = {30,25};
		isMeleeWeapon = 1;
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 80;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\wormcontainer.rvmat"}},
						{0.7,{"gebsfish\data\tackle\wormcontainer.rvmat"}},
						{0.5,{"gebsfish\data\tackle\wormcontainer_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\wormcontainer_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\wormcontainer_destruct.rvmat"}}
					};
				};
			};
		};
		class AnimEvents {
			class SoundWeapon {
				class pickUpItem_Light {
					soundSet = "pickUpCourierBag_Light_SoundSet";
					id = 796;
				};
				class pickUpItem {
					soundSet = "pickUpCourierBag_SoundSet";
					id = 797;
				};
			};
		};
	};
	class geb_BugContainer: Container_Base {
		scope = 2;
		displayName = "$STR_tools_bugcontainer";
		descriptionShort = "$STR_tools_bugcontainer_desc";
		model = "\gebsfish\data\tackle\bugcatcher.p3d";
		// The Fishing Locker's bait spot (data/locker/config.cpp).
		inventorySlot[] = {"GebLockerBait"};
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\bugcatcher_co.paa"};
		itemInfo[] = {"CatchBugs"};
		rotationFlags = 12;
		weight = 140;
		itemSize[] = {1,3};
		itemsCargoSize[] = {10,1};
		allowOwnedCargoManipulation = 1;
		randomQuantity = 2;
		canBeDigged = 1;
		repairableWithKits[] = {5,8};  // duct tape or epoxy -- same as tackle boxes
		repairCosts[] = {30,25};
		isMeleeWeapon = 1;
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 80;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\bugcatcher.rvmat","gebsfish\data\tackle\bugcatcher_mesh.rvmat"}},
						{0.7,{"gebsfish\data\tackle\bugcatcher.rvmat","gebsfish\data\tackle\bugcatcher_mesh.rvmat"}},
						{0.5,{"gebsfish\data\tackle\bugcatcher_damage.rvmat","gebsfish\data\tackle\bugcatcher_mesh_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\bugcatcher_damage.rvmat","gebsfish\data\tackle\bugcatcher_mesh_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\bugcatcher_destruct.rvmat","gebsfish\data\tackle\bugcatcher_mesh_destruct.rvmat"}}
					};
				};
			};
		};
		class AnimEvents {
			class SoundWeapon {
				class pickUpItem_Light {
					soundSet = "pickUpCourierBag_Light_SoundSet";
					id = 796;
				};
				class pickUpItem {
					soundSet = "pickUpCourierBag_SoundSet";
					id = 797;
				};
			};
		};
	};
	class geb_MinnowBucket: WaterBottle {
		scope = 2;
		displayName = "$STR_tools_baitbucket";
		descriptionShort = "$STR_tools_baitbucket_desc";
		model = "\gebsfish\data\tackle\baitbucket.p3d";
		debug_ItemCategory = 6;
		// A two-piece galvanized minnow bucket (pail, perforated insert, lid) this
		// size (33 cm across, 34 cm tall) weighs about 2.9 kg empty; the water adds
		// up to 1 kg more.
		weight = 2900;
		itemSize[] = {3,3};
		itemsCargoSize[] = {4,4};
		// WaterBottle (for the water the bait lives in) passes on Edible_Base's
		// DirectCookingA/B/C slots, and a stone oven or closed barrel takes any
		// Edible_Base there as food. The bucket is gear: its one slot is the Fishing
		// Locker's bucket spot (data/locker/config.cpp).
		inventorySlot[] = {"GebLockerBucket"};
		varQuantityDestroyOnMin = 0;
		varLiquidTypeInit = 512;
		// Vanilla WaterBottle's mask, with the fresh, clean, salt, snow and hot
		// water types (pond, well and rain water) that game updates added.
		liquidContainerType = "1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256 + 512 + 1024 + 2048 + 4096 + 8192 + 16384 + 32768 + 65536 + 131072 + 262144 + 524288 + 2097152 + 4194304 - (1 + 2 + 4 + 8 + 16 + 32 + 64 + 128 + 256) - 32768";
		varQuantityInit = 1000;
		varQuantityMin = 0;
		varQuantityMax = 1000;
		isMeleeWeapon = 1;
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 50;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\baitbucket.rvmat"}},
						{0.7,{"gebsfish\data\tackle\baitbucket.rvmat"}},
						{0.5,{"gebsfish\data\tackle\baitbucket_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\baitbucket_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\baitbucket_destruct.rvmat"}}
					};
				};
			};
		};
		class AnimEvents {
			class SoundWeapon {
				class WaterBottle_in_B {
					soundSet = "WaterBottle_in_B_SoundSet";
					id = 202;
				};
				class WaterBottle_in_C {
					soundSet = "WaterBottle_in_C_SoundSet";
					id = 203;
				};
				class WaterBottle_in_C1 {
					soundSet = "WaterBottle_in_C1_SoundSet";
					id = 204;
				};
				class WaterBottle_out_A {
					soundSet = "WaterBottle_out_A_SoundSet";
					id = 205;
				};
				class WaterBottle_out_B {
					soundSet = "WaterBottle_out_B_SoundSet";
					id = 206;
				};
				class PondBottle_loop
				{
					soundSet = "PondBottle_loop_SoundSet";
					id = 209;
				};
				class WellBottle_loop
				{
					soundSet = "WellBottle_loop_SoundSet";
					id = 210;
				};
				class pickup
				{
					soundSet = "WaterBottle_pickup_SoundSet";
					id = 797;
				};
			};
		};
	};
	class geb_OldTackleBase: Container_Base {
		// Deck-mountable on the jon boat (see data/vehicles/config.cpp).
		// ...and the Fishing Locker's two tackle spots (data/locker/config.cpp).
		inventorySlot[] = {"GebBoatDeck1", "GebBoatDeck2", "GebLockerTackle1", "GebLockerTackle2"};
		// Hidden (1), not just a base (0): until 3.3.2 this class was itself a
		// spawnable box, so a stored one keeps loading until the next wipe. Every
		// color sets its own scope 2; the XML generators list colors only.
		scope = 1;
		displayName = "$STR_tools_oldgreentackle";
		descriptionShort = "$STR_tools_tackle_desc";
		model = "\gebsfish\data\tackle\mediumtackle.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_green_co.paa"};
		rotationFlags = 8;
		weight = 1400;  // a plastic cantilever box this size (47 x 26 x 21 cm) weighs about 1.4 kg
		itemSize[] = {3,2};
		itemsCargoSize[] = {6,2};  // 12 slots (6 until 4.0.0), the small tackle box's grid
		allowOwnedCargoManipulation = 1;
		randomQuantity = 2;
		canBeDigged = 1;
		repairableWithKits[] = {5,8};  // duct tape or epoxy -- same as tackle boxes
		repairCosts[] = {30,25};
		isMeleeWeapon = 1;
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 80;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\mediumtackle.rvmat"}},
						{0.7,{"gebsfish\data\tackle\mediumtackle.rvmat"}},
						{0.5,{"gebsfish\data\tackle\mediumtackle_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\mediumtackle_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\mediumtackle_destruct.rvmat"}}
					};
				};
			};
		};
		class AnimEvents {
			class SoundWeapon {
				class pickUpItem_Light {
					soundSet = "pickUpCourierBag_Light_SoundSet";
					id = 796;
				};
				class pickUpItem {
					soundSet = "pickUpCourierBag_SoundSet";
					id = 797;
				};
			};
		};
	};
	class geb_OldGreenTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldgreentackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_green_co.paa"};
	};
	class geb_OldRedTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldredtackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_red_co.paa"};
	};
	class geb_OldBlueTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldbluetackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_blue_co.paa"};
	};
	class geb_OldPurpleTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldpurpletackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_purple_co.paa"};
	};
	class geb_OldOrangeTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldorangetackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_orange_co.paa"};
	};
	class geb_OldYellowTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldyellowtackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_yellow_co.paa"};
	};
	class geb_OldBrownTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldbrowntackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_brown_co.paa"};
	};
	class geb_OldPinkTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldpinktackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_pink_co.paa"};
	};
	class geb_OldLimeTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldlimetackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_lime_co.paa"};
	};
	class geb_OldLightBlueTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldlightbluetackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_lightblue_co.paa"};
	};
	class geb_OldCamoTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldcamotackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_camo_co.paa"};
	};
	class geb_OldDesertCamoTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_olddesertcamotackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_desertcamo_co.paa"};
	};
	class geb_OldSnowCamoTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldsnowcamotackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_snowcamo_co.paa"};
	};
	class geb_OldPinkCamoTackle: geb_OldTackleBase {
		scope = 2;
		displayName = "$STR_tools_oldpinkcamotackle";
		descriptionShort = "$STR_tools_tackle_desc";
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\mediumtackle_pinkcamo_co.paa"};
	};

	/*

		INSECTS & BAITS

	*/
	class geb_GrassHopper: Worm {
		scope = 2;
		displayName = "$STR_tools_grasshopper";
		descriptionShort = "$STR_tools_grasshopper_desc";
		model = "\gebsfish\data\tackle\grasshopper.p3d";
		rotationFlags = 17;
		weight = 21;
		// The DamageSystem below restates the vanilla parent's hit points in full:
		// "class DamageSystem: DamageSystem" only compiles against a class defined
		// in this same config, and the parent here comes from another addon.
		// 10 hit points as vanilla Worm, with this model's materials
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 10;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\grasshopper.rvmat"}},
						{0.7,{"gebsfish\data\tackle\grasshopper.rvmat"}},
						{0.5,{"gebsfish\data\tackle\grasshopper_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\grasshopper_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\grasshopper_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class geb_FieldCricket: Worm {
		scope = 2;
		displayName = "$STR_tools_fieldcricket";
		descriptionShort = "$STR_tools_fieldcricket_desc";
		model = "\gebsfish\data\tackle\fieldcricket.p3d";
		rotationFlags = 17;
		weight = 21;
		// 10 hit points as vanilla Worm, with this model's materials
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 10;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\fieldcricket.rvmat"}},
						{0.7,{"gebsfish\data\tackle\fieldcricket.rvmat"}},
						{0.5,{"gebsfish\data\tackle\fieldcricket_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\fieldcricket_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\fieldcricket_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class geb_GrubWorm: Worm {
		scope=2;
		displayName = "$STR_tools_grubworm";
		descriptionShort = "$STR_tools_grubworm_desc";
		model = "\gebsfish\data\tackle\grub.p3d";
		rotationFlags = 17;
		// 10 hit points as vanilla Worm, with this model's materials
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 10;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\grub.rvmat"}},
						{0.7,{"gebsfish\data\tackle\grub.rvmat"}},
						{0.5,{"gebsfish\data\tackle\grub_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\grub_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\grub_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class geb_RubberWorm: Worm {
		scope = 2;
		displayName = "$STR_tools_rubberworm";
		descriptionShort = "$STR_tools_rubberworm_desc";
		model = "\dz\gear\food\bait_worm.p3d";
		rotationFlags = 17;
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\rubberworm_co.paa"};
	};

	/*

			HOOKS

	*/

	class geb_Lure: Jig {
		scope = 0;
		weight = 15;
		// Every lure model is thin along X: dropped, it lies on its side (X up either way). Vanilla Jig's
		// 17 (Z up) stood them on their nose or hook once their loot boxes fitted the models.
		rotationFlags = 12;
		absorbency = 0.8;
		itemSize[] = {1,1};
		inventorySlot[] = {"Hook"};
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 18;
					// The materials of the lure models built on this base (curly-tail
					// jig, spinnerbait, spoon and its metal) and their shared hook; each
					// model only has its own and the hook.
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\curlytailjig.rvmat","gebsfish\data\tackle\spinner.rvmat","gebsfish\data\tackle\spoonlure.rvmat","gebsfish\data\tackle\spoonlure_metal.rvmat","gebsfish\data\tackle\lure_hook.rvmat"}},
						{0.7,{"gebsfish\data\tackle\curlytailjig.rvmat","gebsfish\data\tackle\spinner.rvmat","gebsfish\data\tackle\spoonlure.rvmat","gebsfish\data\tackle\spoonlure_metal.rvmat","gebsfish\data\tackle\lure_hook.rvmat"}},
						{0.5,{"gebsfish\data\tackle\curlytailjig_damage.rvmat","gebsfish\data\tackle\spinner_damage.rvmat","gebsfish\data\tackle\spoonlure_damage.rvmat","gebsfish\data\tackle\spoonlure_metal_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\curlytailjig_damage.rvmat","gebsfish\data\tackle\spinner_damage.rvmat","gebsfish\data\tackle\spoonlure_damage.rvmat","gebsfish\data\tackle\spoonlure_metal_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\curlytailjig_destruct.rvmat","gebsfish\data\tackle\spinner_destruct.rvmat","gebsfish\data\tackle\spoonlure_destruct.rvmat","gebsfish\data\tackle\spoonlure_metal_destruct.rvmat","gebsfish\data\tackle\lure_hook_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class geb_SpinnerBait1: geb_Lure {
		scope = 2;
		displayName = "$STR_tools_spinnerbait1";
		descriptionShort = "$STR_tools_spinnerbait_desc";
		model = "\gebsfish\data\tackle\spinner.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\spinner1_co.paa"};
	};
	class geb_SpinnerBait2: geb_Lure {
		scope = 2;
		displayName = "$STR_tools_spinnerbait2";
		descriptionShort = "$STR_tools_spinnerbait_desc";
		model = "\gebsfish\data\tackle\spinner.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\spinner2_co.paa"};
	};
	class geb_SpinnerBait3: geb_Lure {
		scope = 2;
		displayName = "$STR_tools_spinnerbait3";
		descriptionShort = "$STR_tools_spinnerbait_desc";
		model = "\gebsfish\data\tackle\spinner.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\spinner3_co.paa"};
	};
	class geb_SpinnerBait4: geb_Lure {
		scope = 2;
		displayName = "$STR_tools_spinnerbait4";
		descriptionShort = "$STR_tools_spinnerbait_desc";
		model = "\gebsfish\data\tackle\spinner.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\spinner4_co.paa"};
	};
	class geb_Lure1: geb_Lure {
		scope = 2;
		displayName = "$STR_tools_lure1";
		descriptionShort = "$STR_tools_lure1_desc";
		model = "\gebsfish\data\tackle\popper.p3d";
		inventorySlot[] = {"Hook"};
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 18;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\popper.rvmat","gebsfish\data\tackle\lure_hook.rvmat"}},
						{0.7,{"gebsfish\data\tackle\popper.rvmat","gebsfish\data\tackle\lure_hook.rvmat"}},
						{0.5,{"gebsfish\data\tackle\popper_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\popper_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\popper_destruct.rvmat","gebsfish\data\tackle\lure_hook_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class geb_Lure2: geb_Lure {
		scope = 2;
		displayName = "$STR_tools_lure2";
		descriptionShort = "$STR_tools_lure2_desc";
		model = "\gebsfish\data\tackle\purplecrank.p3d";
		inventorySlot[] = {"Hook"};
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 18;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\purplecrank.rvmat","gebsfish\data\tackle\purplecrank_lip.rvmat"}},
						{0.7,{"gebsfish\data\tackle\purplecrank.rvmat","gebsfish\data\tackle\purplecrank_lip.rvmat"}},
						{0.5,{"gebsfish\data\tackle\purplecrank_damage.rvmat","gebsfish\data\tackle\purplecrank_lip_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\purplecrank_damage.rvmat","gebsfish\data\tackle\purplecrank_lip_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\purplecrank_destruct.rvmat","gebsfish\data\tackle\purplecrank_lip_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class geb_Lure3: geb_Lure {
		scope = 2;
		displayName = "$STR_tools_lure3";
		descriptionShort = "$STR_tools_lure3_desc";
		model = "\gebsfish\data\tackle\yellowcrank.p3d";
		inventorySlot[] = {"Hook"};
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 18;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\yellowcrank.rvmat","gebsfish\data\tackle\yellowcrank_lip.rvmat","gebsfish\data\tackle\lure_hook.rvmat"}},
						{0.7,{"gebsfish\data\tackle\yellowcrank.rvmat","gebsfish\data\tackle\yellowcrank_lip.rvmat","gebsfish\data\tackle\lure_hook.rvmat"}},
						{0.5,{"gebsfish\data\tackle\yellowcrank_damage.rvmat","gebsfish\data\tackle\yellowcrank_lip_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\yellowcrank_damage.rvmat","gebsfish\data\tackle\yellowcrank_lip_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\yellowcrank_destruct.rvmat","gebsfish\data\tackle\yellowcrank_lip_destruct.rvmat","gebsfish\data\tackle\lure_hook_destruct.rvmat"}}
					};
				};
			};
		};
	};
	class geb_Lure4: geb_Lure {
		scope = 2;
		displayName = "$STR_tools_lure4";
		descriptionShort = "$STR_tools_lure4_desc";
		model = "\gebsfish\data\tackle\squarebill.p3d";
		inventorySlot[] = {"Hook"};
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 18;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\squarebill.rvmat","gebsfish\data\tackle\lure_hook.rvmat","gebsfish\data\tackle\squarebill_lip.rvmat"}},
						{0.7,{"gebsfish\data\tackle\squarebill.rvmat","gebsfish\data\tackle\lure_hook.rvmat","gebsfish\data\tackle\squarebill_lip.rvmat"}},
						{0.5,{"gebsfish\data\tackle\squarebill_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat","gebsfish\data\tackle\squarebill_lip_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\squarebill_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat","gebsfish\data\tackle\squarebill_lip_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\squarebill_destruct.rvmat","gebsfish\data\tackle\lure_hook_destruct.rvmat","gebsfish\data\tackle\squarebill_lip_destruct.rvmat"}}
					};
				};
			};
		};
	};
	// All 4 spoon lure variants share the same description via the de-numbered
	// $STR_tools_spoonlure_desc stringtable key (the per-variant *_desc1..4
	// entries were removed in favor of one shared entry). Only displayName and
	// the texture differ per color.
	class geb_SpoonLure1: geb_Lure {
		scope=2;
		displayName = "$STR_tools_spoonlure1";
		descriptionShort = "$STR_tools_spoonlure_desc";
		model = "\gebsfish\data\tackle\spoonlure.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\spoonlure_blue_co.paa"};

	};
	class geb_SpoonLure2: geb_Lure {
		scope=2;
		displayName = "$STR_tools_spoonlure2";
		descriptionShort = "$STR_tools_spoonlure_desc";
		model = "\gebsfish\data\tackle\spoonlure.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\spoonlure_white_co.paa"};
	};
	class geb_SpoonLure3: geb_Lure {
		scope=2;
		displayName = "$STR_tools_spoonlure3";
		descriptionShort = "$STR_tools_spoonlure_desc";
		model = "\gebsfish\data\tackle\spoonlure.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\spoonlure_red_co.paa"};
	};
	class geb_SpoonLure4: geb_Lure {
		scope=2;
		displayName = "$STR_tools_spoonlure4";
		descriptionShort = "$STR_tools_spoonlure_desc";
		model = "\gebsfish\data\tackle\spoonlure.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\spoonlure_yellow_co.paa"};
	};
	// All 4 curly tail jig variants share the same description via the
	// de-numbered $STR_tools_curlytailjig_desc stringtable key.
	class geb_CurlyTailJig1: geb_Lure {
		scope=2;
		displayName = "$STR_tools_curlytailjig1";
		descriptionShort = "$STR_tools_curlytailjig_desc";
		model = "\gebsfish\data\tackle\curlytailjig.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\curlytailjig_blue_co.paa"};
	};
	class geb_CurlyTailJig2: geb_Lure {
		scope=2;
		displayName = "$STR_tools_curlytailjig2";
		descriptionShort = "$STR_tools_curlytailjig_desc";
		model = "\gebsfish\data\tackle\curlytailjig.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\curlytailjig_green_co.paa"};
	};
	class geb_CurlyTailJig3: geb_Lure {
		scope=2;
		displayName = "$STR_tools_curlytailjig3";
		descriptionShort = "$STR_tools_curlytailjig_desc";
		model = "\gebsfish\data\tackle\curlytailjig.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\curlytailjig_red_co.paa"};
	};
	class geb_CurlyTailJig4: geb_Lure {
		scope=2;
		displayName = "$STR_tools_curlytailjig4";
		descriptionShort = "$STR_tools_curlytailjig_desc";
		model = "\gebsfish\data\tackle\curlytailjig.p3d";
		hiddenSelections[] = {"Camo"};
		hiddenSelectionsTextures[] = {"\gebsfish\data\tackle\curlytailjig_purple_co.paa"};
	};
	// Feather Jig: the Curly Tail Jig's lead head and hook dressed with brown chicken feathers
	// (tools/featherjig builds the model). Loot only, no recipe.
	class geb_FeatherJig: geb_Lure {
		scope=2;
		displayName = "$STR_tools_featherjig";
		descriptionShort = "$STR_tools_featherjig_desc";
		model = "\gebsfish\data\tackle\featherjig.p3d";
		class DamageSystem {
			class GlobalHealth {
				class Health {
					hitpoints = 18;
					healthLevels[] = {
						{1,{"gebsfish\data\tackle\featherjig.rvmat","gebsfish\data\tackle\featherjig_head.rvmat","gebsfish\data\tackle\lure_hook.rvmat"}},
						{0.7,{"gebsfish\data\tackle\featherjig.rvmat","gebsfish\data\tackle\featherjig_head.rvmat","gebsfish\data\tackle\lure_hook.rvmat"}},
						{0.5,{"gebsfish\data\tackle\featherjig_damage.rvmat","gebsfish\data\tackle\featherjig_head_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat"}},
						{0.3,{"gebsfish\data\tackle\featherjig_damage.rvmat","gebsfish\data\tackle\featherjig_head_damage.rvmat","gebsfish\data\tackle\lure_hook_damage.rvmat"}},
						{0,{"gebsfish\data\tackle\featherjig_destruct.rvmat","gebsfish\data\tackle\featherjig_head_destruct.rvmat","gebsfish\data\tackle\lure_hook_destruct.rvmat"}}
					};
				};
			};
		};
	};
};
