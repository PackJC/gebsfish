/*

	CREATED BY PACKJC
	https://github.com/PackJC/gebsfish
	https://steamcommunity.com/sharedfiles/filedetails/?id=2757509117
	https://discord.com/invite/G8uSGZ8yyf
	Contributions welcome via github

*/

class CfgPatches {
	class gebsfish {
		requiredAddons[]= {
			"JM_CF_Scripts",  // Required for GetRPCManager()
			"DZ_Scripts",
			"DZ_Data",
			"DZ_Vehicles_Water",  // Boat_01 (there is no "DZ_Vehicles" patch)
			"DZ_Sounds_Effects",
			"DZ_Weapons_Melee"
		};
	};
};
class CfgMods {
	class gebsfish {
		dir="gebsfish";
		picture = "gebsfish\data\logo.paa";					// picture in expanded description
		logoSmall = "gebsfish\data\logo.paa";				// icon next to mod name when description is not expanded
		logo = "gebsfish\data\logo.paa";					// logo below game menu
		logoOver = "gebsfish\data\logo_hover.paa";			// logo hovered (CfgMods reads logoOver, as mod.cpp does)
		overview = "DayZ Fish Expansion";  // keep in step with mod.cpp's overview
		action="";
		name="gebsfish";
		creditsJson = "gebsfish/scripts/Credits.json";
		// Without this the engine looks for gebsfish/Anims/cfg/skeletons.anim.xml and
		// logs "ANIMATION (E): Can't load ..." on every start; point it at vanilla's.
		skeletonDefinitions = "DZ/anims/cfg/skeletons.anim.xml";
		author="Geb";
		authorID="0";
		version="4.0.2";
		extra=0;
		type="mod";
		dependencies[]= {
			"Game",
			"World",
			"Mission"
		};
		defines[]= {
			"Gebsfish",
			"GEBSFISH"
		};
		class defs {
			class gameScriptModule {
				value="";
				files[]= {
					"gebsfish/scripts/3_game"
				};
			};
			class worldScriptModule {
				value="";
				files[]= {
					"gebsfish/scripts/4_world"
				};
			};
			class missionScriptModule {
				value = "";
				files[] =
				{
					"gebsfish/scripts/5_mission"
				};
			};
			// The mod's own inventory icons (the fish mount slot's ghost icon and the jon boat's category icons).
			class imageSets {
				files[] = {
					"gebsfish/gui/gebsfish.imageset"
				};
			};
		};
	};
};

class CfgSoundSets {
	class baseCharacter_SoundSet;
	// Played by each warned player's own client on its own character (the
	// server picks who is in range), so it is a plain, non-positional sound:
	// a positional one needs mono samples and a range, and these are stereo.
	class PredatorWarning_SoundSet {
		soundShaders[] = { "PredatorWarning_SoundShader" };
		volumeFactor = 1.0;
		spatial = 0;
		doppler = 0;
		loop = 0;
	};
	// Reel-in minigame (GebReelHud): played by the fishing player's own
	// client at its own character, so only that player hears them. Mono
	// samples, positional like vanilla's fishing sounds (baseCharacter).
	// Made by tools/reelsounds/make_reel_sounds.py.
	class geb_ReelClick_SoundSet: baseCharacter_SoundSet {
		soundShaders[] = { "geb_ReelClick_SoundShader" };
	};
	class geb_LineCreak_SoundSet: baseCharacter_SoundSet {
		soundShaders[] = { "geb_LineCreak_SoundShader" };
	};
	class geb_LineSnap_SoundSet: baseCharacter_SoundSet {
		soundShaders[] = { "geb_LineSnap_SoundShader" };
	};
	class geb_Heartbeat_SoundSet: baseCharacter_SoundSet {
		soundShaders[] = { "geb_Heartbeat_SoundShader" };
	};
};

class CfgSoundShaders {
	class baseCharacter_SoundShader;
	class PredatorWarning_SoundShader {
		samples[] = {
			{ "gebsfish\data\sounds\predator.ogg", 1 },
			{ "gebsfish\data\sounds\loon-wail-3x.ogg", 1 } ,
			{ "gebsfish\data\sounds\loon-short-warning.ogg", 1 }

		};
		volume = 1.0;
		range = 50;
	};
	class geb_ReelClick_SoundShader: baseCharacter_SoundShader {
		samples[] = { { "gebsfish\data\sounds\geb_reelclick", 1 } };
		volume = 0.8;
		range = 15;
	};
	class geb_LineCreak_SoundShader: baseCharacter_SoundShader {
		samples[] = { { "gebsfish\data\sounds\geb_linecreak", 1 } };
		volume = 0.7;
		range = 15;
	};
	class geb_LineSnap_SoundShader: baseCharacter_SoundShader {
		samples[] = { { "gebsfish\data\sounds\geb_linesnap", 1 } };
		volume = 1.0;
		range = 25;
	};
	class geb_Heartbeat_SoundShader: baseCharacter_SoundShader {
		samples[] = { { "gebsfish\data\sounds\geb_heartbeat", 1 } };
		volume = 0.9;
		range = 5;
	};
};
