# MAYBE_ISSUES — repo audit findings

Living list of unresolved maybe-issues. Delete entries as they are resolved.

Fixed 2026-10-18: F1, 21 fish drawn over the water (crisp and bright under it, not
tinted like the other fish). Their skins' soft alpha made the engine alpha-blend them,
and blended surfaces are drawn after the water. Their materials (`<fish>.rvmat` and
`<fish>_rotten.rvmat`, 42 files) now set `renderFlags[]={"AlphaTest32"}`, as vanilla's
hair, fur and leaf crowns do on the same kind of DXT5 soft-alpha texture, so the fins
are cut at alpha 32 and the fish is drawn with the solid objects. The skins stay DXT5
with their own alpha; only the cut edges changed: the photo background (white, black)
was taken off the fin rims and the hidden texels padded with fin color, and a few
stray specks went. Threshold 32 keeps the cutthroat's and the wrasse's half-see-through
fins whole (at 128 they break up). Runtime case 167.

Resolved 2026-10-19: G1, the red-bellied piranha's provenance. The mesh and the
photo-derived color and normal maps `tools/piranha` builds it from
(`Desktop/Piranha/Models_F0801A026`) are Cole's; he holds the rights to them, and
README.md credits them.

Latest review: 2026-10-09, a bug hunt over every script, config, material,
tool and wiki page, then every open finding fixed or decided on Cole's word
("fix it all"; both in the list below). Nothing is open. Before it, 2026-10-05, evening — a
fifth full pass after the fish mount
rework (scripts, configs, models, materials and the stringtable, the docs, the
wiki, the config editor and the tools), checked against the decompiled game;
the scripts also got a static compile check (no local declared twice in a
function, every override matching its base, no string literal over 900 bytes)
and the new mount models went through DayZ Tools' binarizer. Its open findings
are C1-C11 under "Open — 2026-10-05 review (fifth full pass)". Fixed the same
day: a 3.3.2 mount's trophy too big for the new small plaque can be taken off
(it was stuck there for good), the mounts' size check and pose follow a
subclass of a listed fish, a ruined board takes no fish, a ruined cooler stops
holding its contents' temperature (a frozen fish in it never thawed or rotted),
a stray brace in data/tools/Model.cfg, the boards' nameplate edges had no
texture area and a needless shadow setting, the unused `class Rope;` in the
tackle config, and docs that were wrong: three spears that are two Improvised
Spears, four color rods that are ten, the mount size lists (sockeye, tuna and
seven reef fish), the rubber worm "lost like a hook", bait being needed to
fish, the bait formula without its cap, the rarity tiers, vanilla items under
the wrong names, the Items-tab crafting card, the editor's spear predator
label ("per stab", it is per fish landed) and fish-tab caption, the stringtable's
`original` column (20 rows) and the slot label "Wooden Fish Mount" (runtime
cases 96-99). Then, on Cole's word, C3 (the Bamboo Fishing Net mends with
Netting only, no Sewing Kit), C6 (the fishing clothes are typed as clothes
in the generated types.xml), C5 (every classname lookup in the config files
ignores case: GebSameClassname) and C8 (the tackle boxes take the gloves by
geb_FishGloves_Base) (runtime cases 100-101), and C1 (a fish only goes on a
board standing in the world, so a carried board can't take one; runtime case
97).

Fixed on Cole's word: B14. The seven color textures whose alpha no model
uses (the four medium tackle boxes, the European crayfish, the great white
and the snow crab, measured over every face that samples them) are DXT1 now,
their unused texels padded with the nearest color; the bowfin, brook trout
and walleye keep their alpha, which cuts their fins' outlines (the walleye's
spines, for one), so the review had them wrong. The brook trout's misspelled
" Forcenotalpha" model property, which did nothing, is gone rather than
switched on: turned on it would have pushed the fin cut-outs into the opaque
pass (runtime case 102).

Fixed on Cole's word (2026-10-06): B13's fish half, C4 and Watch 14. The
models keep their size and every fish now weighs what its model shows (48
species changed, e.g. the angelfish 300 g -> 11 kg, the pike 4.5 -> 23 kg, the
yellowfin tuna 12 -> 3 kg; the giants their real weight, up to 2.5 t for the
great white; the crayfish, which the first survey missed, 200 -> 50 g for
their 13 cm model), so the mount sizes that go by the models fit the weights
too. Each catch's weight now rides on its quantity the way vanilla's carp's
does (an eighth fixed, the rest per unit): a full fish weighs exactly its
figure, without the 1 g a unit it used to inherit on top (1 kg on a fish,
149 g on the Shrimp-based small catches), and a part-eaten or less full one
weighs less (runtime case 103).

Fixed 2026-10-06 on Cole's word ("fix all these"):
- Docs: the predator chances now include spear fishing and the master switch
  (B18, also in general.json's help text); a reel-in with no bite never costs
  the bait, only rarely the hook (B19); "The five methods" (B20); the treasure
  odds are averaged over each container's slot range (B21: Rag 45.0%, black
  caviar 4.6%, about 1 in 107,600 catches); the CHANGELOG's pick-weight formula
  has the water temperature and the cap (B22); the last GetGame() call is
  g_Game (B23).
- C7: the tolerance stays (snapping to the server's reading would desync honest
  casts at every dawn and dusk); the comments now say what it guarantees and
  what it allows.
- C11: the vanilla rows live in tools/vanilla_mount_poses.json, and
  `build_mount_poses.py --dz <root>` recomputes them from the debinarized game
  models and flags a new *_live.p3d catch (checked: all five reproduce exactly).
- A8: a startup check names every net or spear catch row whose Environment
  isn't 1-3, a treasure container with MaxItems 0 or Min above Max, health
  levels out of order, a predator row with MaxCount 0, and a bait row or
  preference with no classname, saying what each will do; nothing is changed.
  The Environment and item-count help texts say to always set them.
- A18: the CanSaveItemInHands override on the giant fish is gone (the game asks
  the holder, so it never ran; nothing changes in game).
- A19: the log pruner and the old-layout sweep tell a folder from a file by
  whether it opens as a file (FileAttr.DIRECTORY is 0, so the old test always
  passed); subfolders no longer log "Could not copy" on every boot.
- A20: the fish.json validator names a skipped row as it sits in the file, with
  its classname and the reason.
- B26: the jon boat's Model.cfg lost the bones, sections and animations its
  model doesn't have (camo1, damage_unhide, zbytek, lever, and EngineFolding,
  whose "tilt" source neither the config nor the engine provides); binarize
  gives the same warnings as before. GebsfishBanner.txt and data/proxy/model.cfg
  are deleted (Cole's OK).
- A35: the plan's tests moved here (runtime case 104) and
  FILEGEN_UPGRADE_PLAN.md is deleted (Cole's OK).
- A3: fish.json and bait.json rename geb_Bonita to geb_PacificBonito on load,
  before the version merge, so a 3.3.2 server keeps its bonito tuning and its
  bait preferences; a file that already has both (Cole's test profile) drops
  the old row. The config editor flags classnames it doesn't know (geb_Bonita
  reads "renamed geb_PacificBonito in 4.0.0"), and What will bite? renames it
  the same way and leaves out other unknown species.
- A4: the predator warning sound set is non-positional (each warned client
  plays it on its own character, and the samples are stereo), its shader has a
  range, and AddonBuilder's "files to copy directly" list now has *.ogg (in its
  user.config; the sounds never reached the PBO). Needs a rebuild (case 108).
- A23: the Yellow Crankbait's 188 clear-lip faces use their own flat
  yellowcrank_lip.rvmat (+ _damage/_destruct, copies of the purple lure's), named
  in its healthLevels; binarize gives the same warnings as before.
- A27: exclude.lst (DayZ Tools/Bin/PboUtils) also lists the top-level
  Workbench/, .claude/, .vs/, .idea/ and .github/ folders and the root tools/
  JSON files by name (*_manifest.json, *vanilla_mount_poses.json), never a
  tools folder pattern. Both tool settings files were backed up first.
- B17: the config editor no longer blanks a tab on a row it can't draw (a null
  row, a fish, bait or preference without a classname, a section that isn't an
  object, a null row in any general.json table): the row is named in a notice
  with Remove (and a Set Classname box), stays in the download unless removed,
  and anything else that throws shows a red notice and one toast while the rest
  of the tab and the download bar stay.
- C10: the nine fish fields (six weather multipliers, TempMin/Optimal/Max) have
  help buttons, and so do Catch chance, the bite rhythm, the bait multipliers
  and every general.json table. Checked with a fake-DOM harness (209 checks on
  Cole's 3.3.2 files) and in a browser.
- C9: tools/extract_vanilla.py builds a local folder of the vanilla models the
  rods, clothes and Rubber Worm use (debinarized, PBO prefixes kept; never in
  the repo), render_p3d.py finds them with --dz, and their render settings live
  in build_item_manifest.py's MODEL_OVERRIDES (which prints every class it
  skips). All 61 pictures rebuilt; 60 are pixel-identical to the published ones.
- B25: the manifest records each class's materials per slot and render_p3d.py
  applies them per slot; the five jon boat pictures were re-rendered (their own
  hull relief, and no gray proxy shard).
- B8 (2026-10-07, Cole: "it should be like vanilla fish rotting"): the catches
  look like vanilla food. Vanilla food has no worn/damaged/ruined looks (its
  healthLevels are empty) and only swaps to a rotten material; ours had both on
  the same part, so a rotten fish at full health might have looked fresh. The 78
  damage blocks in data/fish/config.cpp are gone: whole fish, creatures, crabs,
  lobsters, crayfish, fillets, crab legs, lobster parts and caviar inherit their
  bases' or vanilla's (same hit points, empty looks) and keep their rotten look.
  The bait bugs don't rot and keep their wear looks.
- A10 (2026-10-08, Cole: "do option 1"): a predator spawn point whose walkable
  surface sits more than 1 m above the bare terrain (a roof, a bridge, a big
  rock) is skipped like water, and another of the 20 tries is used; with no
  open ground anywhere in the ring the spawn is skipped. Vanilla never meets
  this: its wolves and bears come from the Central Economy's territories, out
  in the wild, never from a point picked next to a player.
- C12 (2026-10-08, Cole: "yes do it"): general.json, bait.json and fish.json
  put the current help text in every ...Info field on each start (each
  section and every table row in general.json), copied by name from freshly
  made objects (GebRefreshInfo, which uses Enforce's reflection: the typename
  variable list and EnScript.SetClassVar). Settings are never touched, and a
  file is only rewritten when a text actually changed, so a same-version
  restart still leaves it byte-identical. junk.json keeps its own refresh.
- A13 (2026-10-08, Cole: "okay then fix it"): every item model has a physics
  shape. The seven hard lures (an empty Geometry LOD) got a box round the lure,
  Component01 and a mass; 13 Geometry LODs and 6 View/Fire LODs without a
  component got Component01; 29 boxes copied from other models (the pike's ran
  25 cm past each end, the bonito's 63 cm out to one side, the bullfrog's,
  minnow's and salamander's were a twisted shape) were refitted to their own
  model, a creature's box hugging its body's thickness the way vanilla's fish
  boxes do, so it lies on its side instead of on a fin tip. Every Geometry LOD
  without a mass took its item's full config weight (no config weight: 0.5 kg,
  the grub 0.05). The crab legs, which are auto-centered, kept their boxes (a new
  one would have moved them). Checked with the binarizer: every "No
  components" warning gone, no new warning, autoCenter and boundingCenter
  unchanged on all 83 models (scratchpad a13/).
- B9 (2026-10-08, Cole: "okay fix this"): the jon boat's Geometry, buoyancy,
  Land Contact, Roadway, View and Fire Geometry LODs are rebuilt round its own
  hull, seats and motor (they were vanilla Boat_01's): the hull's flat bottom,
  straight sides, raked bow and transom, the outboard's head and leg (the leg
  below the hull and the propeller in the view and fire LODs only, as vanilla
  leaves them out of the physics). Mass stays 900 kg, spread so the boat floats
  level (center of mass 3 cm behind the center of buoyancy; 17 cm draft against
  vanilla's 21). The walkway is the floor (and the bow deck), not a plane 30 cm
  past each side. The fire geometry's driver hit proxy sits where the view
  geometry seats him; passenger 1 sits on the bow deck, 2 and 3 side by side on
  the middle bench (they were the Zodiac's seats). Damage zones keep their
  names, now on the hull's bottom, sides and bow and on the motor; the motor's
  pieces carry `engine`, so they turn with the steering. Binarizer: the two
  "component faces less than 4" warnings gone, nothing new (scratchpad b9/).
- A24 (2026-10-08, Cole: "yeah fix it all"): 27 models have a real chain of
  detail levels, built from each one's full-detail mesh by an edge-collapse
  simplifier: every corner that stays keeps its position, normal and UVs (all
  UV sets), texture, UV, sharp-edge and named-selection boundaries hold, a
  point of an animated part (the jon boat's engine, propeller and tiller) only
  merges into one of the same part, a double-sided sheet (the net's bag, the
  jellyfish's tentacles) is simplified on one side and its back rebuilt from
  it, and each level stays within a set distance of the full model both ways
  (0.4 % of its middle dimension for LOD 0 up to 3.5 % for the sixth), so
  legs, fins, handles and hooks keep their shape. The jon boat keeps its
  32,751-face model for close up and steps down to 16,005, 8,005, 3,205, 1,205
  and 599 faces. The snow crab, flathead mullet, blue tang, jellyfish, lobster,
  snakehead, snail and grasshopper have a lighter full-detail model (about
  half the faces or less, the same look up close); the lobster's and angel
  shark's meshes were stored twice (one copy dropped); the angelfish, angel
  shark, chinook and lobster no longer repeat their first level; the
  flounder, gar, hammerhead, hairtail, bait bucket and worm container step
  down evenly; the six lures, the knife, the net and the small tackle box (one
  level each) have two to four. Teeth, rivets and leg hairs go from LOD 2 or
  3; eyes stay. The chinook was stored as loose triangles (every face its own
  corners), so it was welded first; where a model's own lighter levels were
  sound (the jellyfish's, the grasshopper's last two) they carry on. Normals
  of the simplified levels were checked and mended (none lit from behind).
  Shadows: DayZ has no shadow LODs (none in about 1,350 vanilla models); the
  binarizer draws a model's shadow from its last visual level and switches
  shadows off when that level has about 2,000 faces or more (1,877 passed,
  2,044 did not) unless it carries lodnoshadow. It had switched them off for
  the snow crab, blue tang, alligator gar, angel shark, black devil snail,
  jellyfish, hairtail, small tackle box and bamboo net; all nine get a light
  enough last level now (the jellyfish's, 1,252 faces, made from its own
  lowest level with UV seams let go, so its far texture may smear a little).
  The jon boat's levels carry lodnoshadow=1 exactly like vanilla's rubber boat
  and sedan, so it stays as vanilla. Binarizer: the "LODs not ordered by face
  count" and "Too detailed shadow lod" warnings gone, nothing new, autoCenter
  and boundingCenter unchanged on all 27 (scratchpad a24/).
- C2 (2026-10-08, Cole: "fix c2 and a9"): a fish mount skips vanilla's
  ground-placement tests (the two box tests, base, roof clipping, height) only
  while it hangs on a wall. Standing on the floor it gets them all, the two box
  tests measured where the board stands (vanilla's put the box half a board
  too high, taking the origin for the bottom), so it can't be stood in a
  doorway or through a door, a car or a tent. Wall or floor is decided the same
  way on the client and on the server, from the board's own position: five
  short rays out of its back (the middle and four points towards the corners)
  must meet a wall within 6 cm, the middle and at least three of the others.
  Only things that stay put count as a wall: the ground, rocks, trees, map
  buildings and player-built walls; a building's door, a vehicle, a tent or
  any other item does not, so a board hung on a door is no longer left
  standing in the doorway once the door opens.
- A9 (2026-10-08, same ask): each fishing cycle's length (5.5-6.5 s by the
  hour) comes from the cast's snapshot hour on both sides (a modded
  FishYieldItemBase.GetCycleTimeForYieldItem), not from each side's own clock,
  so a cast started around one of the 13 hours where the length changes no
  longer runs different cycles on the client and the server.
- Sixth audit pass (2026-10-08, Cole: "go through the entire app and look for
  more issues, files that aren't used"): every file in data/, gui/, docs/ and
  tools/ is referenced or a valid manual tool, all 434 stringtable keys are
  used, every JSON setting is read by gameplay code, and the wiki builders
  reproduce their files exactly. Done on Cole's word: a stray crash dump and an
  empty script folder removed (Recycle Bin); the five mount poses the LOD work
  moved (lobsters, jellyfish, blue tang, snow crab; under 0.5 mm) regenerated;
  the snow crab's color and relief maps cut to 1024 (the color map was the
  mod's only 4096, 6.6 MB). Script clean-up: dead helpers gone (the logger's
  unused Reset and never-set level filter, PrepareFish.GetInclusiveRandom, the
  debug out-parameters of the per-species weather multiplier and the bait
  lookup that nothing read); the one Debug line that ignored DebugLogs and the
  routine Info lines (client config sync, yield-registration progress, the
  per-player connect line) now log only with DebugLogs on; seven stale
  comments corrected. Also on Cole's word: the old Workbench/ folder (dev
  project settings, an empty plugin file, a plugin calling a missing .bat) went
  to the Recycle Bin; docs/logo.paa and .github/logo.paa stay.
- DayZ 1.30 script folders (2026-10-08, Cole: "fix this on the entire app
  too"): DayZ 1.30 Experimental (1.30.164014) silently skips a CfgMods script
  folder whose path has a backslash (no error, no log line; 1.29 loads it; it
  looks like Bohemia's DZEXP-134 FindFile bug). config.cpp's three script
  modules were "gebsfish\scripts\3_Game" etc., so on 1.30 none of the scripts
  loaded. Now "gebsfish/scripts/3_game", "/4_world", "/5_mission" (also the
  folders' own case). Nothing else in the repo declares script modules;
  imageset, logo and texture paths aren't affected. CfgConvert binarizes the
  config and reads the three paths back unchanged. Runtime case 123.
- D3 (2026-10-08, Cole: "fix this"): one copy of each piece of duplicated
  script code. The three generated XML files share GebXmlFiles (3_game): their
  folder, the version line the types files are skipped by, and the five jon
  boats, which were written out three times. The bamboo net and the spear share
  ActionGebWaterBase, the water type each reads where the player aims, sends
  with the action and checks on the server. The minnow, bullfrog and
  salamander share geb_LiveBaitBase, their hooked look. Every classname
  comparison goes through GebSameClassname (the catching context's
  ClassnamesMatch is gone, the containers' checks use it), the find-chance
  rolls of the net, the spear and both digs use GebRollChance, and the three
  health-level rolls (treasure, hooks found in fish, junk) GebRollHealthLevel.
  No behavior change: a FindChance of 1 now skips the roll everywhere, as the
  net and the digs already did. Item class names are untouched.
- Bug hunt (2026-10-09, Cole: "look for bugs anywhere in the program, fix
  white spaces and code hygiene in the entire app, do not review
  stringtables"): four agents read every script (against the decompiled
  game), config, material, Model.cfg, tool and wiki page. Fixed: on a
  dedicated server the mod's catches were never put back on a map gebsfish.c
  doesn't hook whose world data clears the catch list (vanilla MissionServer
  builds the world data a second time once the gameplay settings load, with a
  new catch list, after both checks had run on the first; the server now
  checks again in OnGameplayDataHandlerLoad, runtime case 124); treasure loot
  skips what a gebsfish container listed in TreasureContainers would refuse
  (runtime case 125); containers.c's comment that the cargo checks keep craft
  results out (a new item placed by classname is never checked: vanilla's
  CreateInInventory finds the spot by type, before any item exists to ask
  about); the wiki's fish table works from the keyboard, a malformed % in a
  wiki link no longer throws, the config editor only asks for pictures the
  wiki lists, and the counts the barracuda changed (80 species, the sea pool
  29 / 282 and its odds, the great white's 157 / 108, the Medium Fish Mount
  list, also in the CHANGELOG); the manifest builders refuse an option as the
  output path; extract_vanilla and batch_gifs survive undecodable output; the
  CHANGELOG's bonito note (the old rows are renamed on load). Hygiene:
  whitespace, indentation and final newlines in 13 4_world, 7 3_game/5_mission,
  54 config/material and 7 tool/wiki files (each keeps its own tabs or spaces
  and line endings; a token check shows only whitespace and comments changed in
  the scripts, and CfgConvert gave byte-identical output for all 287 configs,
  rvmats and Model.cfgs after the whitespace pass); about twenty wrong
  comments (the JSON string limit and the BiteSpeed crash in
  gebsfishConfig.c, the dawn and storm examples, a vanilla method that doesn't
  exist, the caviar example and others); the unused `class ItemBase;` in
  data/tools/config.cpp, the Rubber Worm's two unread textures, a repeated
  help-text refresh in GebJunkConfig.Backfill and three debug lines that never
  printed on a client (checked before the server's config was in). On
  Cole's word, the stray grep.exe.stackdump at the repo root (an untracked
  crash dump from a Git Bash grep) went to the Recycle Bin.
- Fix it all (2026-10-09, Cole: "fix it all"): every open finding, by four
  agents, then the lead's review against the decompiled game. A2: the old
  classes load as hidden scope 1 aliases until a wipe:
  geb_Fun{Yellow,Red,Purple,Green}Tackle on their twins (with duct tape and
  epoxy repairs, geb_repairlegacytackle.c) and geb_Bonita on geb_PacificBonito
  (it fillets by the Pacific Bonito's row). geb_BonitaFilletMeat got no alias at first (old fillets
  went); since 2026-10-12 (Cole) it is a hidden alias of
  geb_PacificBonitoFilletMeat too. fish.json rows naming it are renamed on load.
  E1: on Cole's word ("remove filleting fish from other mods") a fish fillets
  only by its own class's fish.json row, never a parent's; each vanilla
  Prepare* recipe takes only its own fish, so a modded fish with a row shows
  one fillet option, not two (Watch). E2: a crafted mount goes to the first
  normal inventory spot, never into a filtered container that refuses it, else
  the ground. E3: the fillet recipes no longer list vanilla's fish twice, or
  each fish knife next to the HuntingKnife entry it already matches. E5: the
  wiki builder files the Rubber Worm as a lure, as the posters do. D1: the king
  and snow crab are carried one-handed like the lobsters (5 kg and 1.5 kg, both
  under the two-handed fish); in-hands profiles follow config parents, so the
  aliases carry like their parents. A16: a refused cast releases the rod's
  reservation and says "Nothing seems to be biting here..."
  (str_action_nothingbiting, all 14 languages). #28: ConfigSync goes with no
  target, and the main menu no longer drops the config when it closes: the
  config arrives while the menu is still up, so every join from the menu lost
  it until a respawn; the next menu or offline game drops it instead. A11: the
  Chernarus hook was deleted (vanilla's base does the same), then put back on
  Cole's word 2026-10-10; all three map hooks stay (Watch). #26: settled from the engine: a section missing from the
  file loads as an all-zero object, never null, a missing list as an empty one,
  and fields in loader-made sections and rows as 0. Backfill now asks the file
  which keys it holds (GebJsonKeys), so an upgraded server gets the new
  sections (spear fishing, treasure) with their defaults instead of switched
  off. E4 went to Watch. Runtime cases 126-130.
- Reviews of the fix-it-all changes (2026-10-11, two agents acting as the
  compiler and a runtime reviewer, checked against the decompiled game): no
  compile errors. Fixed from them: GebJsonKeys reads the file line by line
  (string.Get walks the whole string to its end on every call, so the
  character-by-character pass over a whole file cost the square of its size,
  an estimated 3-8 s per start on bait.json); a file it can't read re-seeds
  nothing (it answered "missing" to everything, and the defaults would have
  been saved over the admin's file); fish.json and bait.json are only asked
  when their loaded list is empty; a config the main menu or a client's game
  leaves is marked stale (g_GebConfigStale) and dropped at the next menu or
  offline game, so a direct offline start or restart no longer loads it twice;
  one geb_FilteredContainerBase.GebCreateInInventory places the crafted mount
  and treasure loot (the treasure now checks a container an earlier slot put
  inside, too); a vanilla fish with no fish.json row gives vanilla's two
  fillets. E8 (hidden aliases on the ground) went to Watch, accepted.
- A36 (2026-10-11): everything committed and pushed to testing on Cole's word
  (d1f744c, then d592cfd merging PR #118); nothing the mod or the wiki needs
  is untracked.
- B24: the ten-color rods, raincoats and wellies have their own descriptions
  (one key per color, all 13 languages), in game and in the wiki gallery.

Cole's asks, 2026-10-06: every lure hook is the Purple Crankbait's light silver
(the flat mid-gray color with a shared lure_hook.rvmat, a copy of the purple's
hook material, + _damage/_destruct in healthLevels): the popper's, yellow
crankbait's and squarebill's trebles, split rings and hangers, and the curly
tail jig's hook (welded into its body mesh, picked by the neutral dark gray it
samples and taken out of the Camo selection so the four colors don't paint it
again). The Squarebill was then reworked on Cole's word: its own square bill
(441 faces, the face untouched) is the other lures' clear blue plastic
(squarebill_lip.rvmat), and its hooks are the Purple Crankbait's two hook sets
(eyelet, split ring, treble, at twice the purple's size) on its belly and tail
eyelets. The old hardware went: the tail treble pieces, the belly treble that
was welded into the body, the red split ring, a welded hook point, and the
belly opening where the old eyelet entered was closed in the belly's color.
Then ("the invisible piece be two pieces because now you can see through
it"): the head's skin and the bill were both open where the bill was welded
in, so through the clear bill you saw into the hollow head; both openings are
capped now (the head's in its own texture), and every clear face has a
reversed twin, so the game draws the near and the far side of the plastic.
All four models binarize with the same warnings as before; their wiki pictures
were re-rendered. (The Yellow Crankbait briefly got the purple's round lip;
Cole had meant the Squarebill, so the yellow one keeps its own lip, with A23's
flat lip material.)

Dropped as intended: B5, a treasure container rolled Ruined spilling its loot
at the next restart. Cole: anything ruined should spill its loot on restart,
as vanilla's ruined containers do. Also not issues on Cole's word
(2026-10-06): A14, containers holding more than they take up, and A25, heavy
fish that fit a backpack (both balance calls); B4, a Bait Bucket stored in a cooler on 3.3.2 falling out on
the 3.3.3 update (coolers refuse the bucket since 3.3.3), and B13's lure half,
the crankbait models being longer than vanilla's 7.7 cm jig (yellow 32 cm,
squarebill 29 cm, purple 18 cm); listed so nobody re-flags them.

Previous review: 2026-10-05 — a fourth full pass (scripts, configs and models,
the docs, the config editor and the tools; stringtables left out), checked
against the decompiled game and engine. Its findings are B1-B26 under "Open —
2026-10-05" below. It also caught a bug in the day-old jon boat events file,
fixed the same day: the economy clears an event's flags when a later file
leaves them out, so gebsfish-events.xml switched off remove_damaged (wrecks
never cleaned up); it now repeats the map's own flags line. Fixed with it: the
wiki's bait-pairing count, the tackle-box text (bitterlings and sardines, fish
knives), the fish render manifest after the cooked looks, and
build_wiki_assets.py writing pictures for renders that aren't species.
Fixed after the review the same day: B1, B2, B3, B6, B7, B12, B15 and B16
(runtime cases 78-85), most of B24 (the gallery pictures), and B10: the fish
mount now comes in three sizes, each refusing catches too big for it, with
every species posed side-on (runtime cases 92-94), and B11: vanilla's carp,
mackerel, walleye pollock and steelhead trout mount too (runtime case 95). Added the same day: the
fishing clothes in ten colors, with raincoats and wellies, and every color
matched across the mod (runtime cases 86-91).

Previous review: 2026-10-04 — a third full pass (scripts, configs and assets,
the docs, the config editor, the tools and the packaging; translations left
out), checked against the decompiled game. Its findings are A1-A36 under
"Open — 2026-10-04" below; ten of them (A1, A5-A7, A12, A15, A17, A21, A22,
A26) were fixed the same day, and A28-A34 and A25's container weights on
2026-10-05.

Previous review: 2026-10-02 — a second full pass (scripts, configs, docs, the
config editor, the stringtable and the tools), again checked against the
decompiled vanilla game. It fixed in source: the fish mount hanging in mid-air
and replaying a random deploy animation, Sakhal snares catching poultry, gear
despawning after 2 hours untouched (now vanilla's 4), the mount and net recipes
using up planks, wire or sticks that were part of a fence, gate, battery or
shelter, Lake Trout without roe, the editor's fillet range, about 25 wrong
statements across the README, wiki, CHANGELOG and the config help text, and
the stringtable's swapped, stale and garbled translations. It also added the
editor's "What will bite?" simulator. None of its findings are still open:
#32 (a hooked worm dying mid-cast) was dropped as not an issue, and the
rest were fixed the same day: #29 (the main menu running the
server's config code on players' PCs), #30 (the first bug-dig after a restart
canceling itself; digging bugs is now crouch-only), #33 (spawned predators
never cleaned up), #34 (a timer per live worm), #41 (the net's crayfish
allow-list and the Bait Bucket docs), #31 (net catches skipping the net's
allow-list), #35 (chat messages in the server's
language), #36 (a copy of vanilla's signal timing, removed), #37 (the config editor leftovers), #38 (the tools), #39 (Sakhal's sea
almost half junk; junk is now a set share of rod catches), #40 (custom maps
without a hook that clear the catch list wiping the mod's fish), the old #9
(the root config's hover-logo key) and #42: every item description in all 12
languages checked against the English and rewritten where wrong, about 480
item names corrected, the Traditional Chinese column converted to Traditional
characters, the English texts that described the wrong fish (angelfish,
redbreast sunfish, lake sturgeon, yellow caviar) rewritten in every language,
and Bonito (now Pacific Bonito), Yellowtail Snapper and In-Line Spinner renamed in English.
Also fixed that day: #23 (the Bait Bucket keeps its water, but ovens, barrels
and coolers no longer take it as food), #16 (the fish-knife fillet speed lived
on the shared recipe, so the server could use another player's knife and
leave you stuck in the animation) and two of #28's items (config saves into a
missing folder, the mount hologram's placement checks), then #1 (the version
is 3.3.3 everywhere) and #28's config tidy-up (vanilla's food classes declared
at the top level, texture overrides aimed at the models' real parts). The
jon boat's `Crew`/`Driver` declarations stay: the boat defines its own seats.
On 2026-10-03 every gebsfish model got its own worn, damaged and ruined
looks, and the whole-fish bases got their `cs_raw` lists back: vanilla's
`FoodStage.UpdateVisualsEx` reads entry 0 of them on every spawn, and no
vanilla food item leaves them empty. The same day, #28's hook-in-fish reward
moved out of the inventory: it now drops on the ground with the fillets, so a
worm container, bug catcher or bait bucket can't take it. Cooked looks for
the crab and lobster parts and rotten looks for whole fish shipped too,
including the Pacific cod (#43) once a hidden tuna-textured scrap inside its
model left the retexturable part.

Previous review: 2026-10-01 — compared against the decompiled vanilla game (build
125372: the complete script source, every debinarized vanilla config, the CE
XML, and the engine's native C++), which settles questions earlier audits could
only guess at. Last full audit: 2026-09-10 (scripts, configs, stringtable,
seeded pools, asset paths, wiki data, and `docs/config-editor.html` — binaries
excluded). Prior full audit: 2026-08-18.

The 2026-10-01 review closed #5, #7 and #8 (vanilla/engine show they can't
happen) and fixed its confirmed bugs in source: generated types.xml marking all
gear `crafted="1"` (never spawned as loot), whole fish and live bait that never
rotted, Shrimp not working as bait, the bamboo net recipes eating whole Netting
stacks, the misspelled `alignHologramToTerain`, container repair kit ids, the
low-resolution treasure roll, an empty `ResultBonus` passing validation, wrong
FishQuality / bait-loss docs, client and server disagreeing on bites (now one
cast snapshot plus the map's water temperature), and the "after a catch"
predator/treasure rolls firing when nothing was caught. A second pass the same
day fixed #6, #17, #18, #19, #21, #24, #25, #27 and most of #28, and settled
the balance calls #20 (fillets now poison and fill like vanilla) and #22
(fishing gloves lost the NBC chemical protection) -- see the CHANGELOG. From
that review: #15 and #16 are likely bugs to fix and test, #23 needs a decision,
and #26 and #28 are lower-priority notes.

---

## Open — 2026-10-09 bug hunt (seventh pass)

Findings E1-E5 (E for this pass): all settled the same day (the list at the
top); E1 and E4 are under Watch. A test server that generated
gebsfish-types.xml / -spawnabletypes.xml / -events.xml under an earlier
3.3.3 build keeps those files until VERSION_GEBSFISH changes: delete them
once before testing (as runtime case 122 does).

## Open — 2026-10-08 audit (sixth pass)

Findings D1-D3 (D for this pass): D2 is under Watch, D3 was fixed the same
day and D1 on 2026-10-09 (the list at the top).

## Open — 2026-10-05 review (fifth full pass)

Findings C1-C11 (C for this pass). Each was checked against the code; the ones
fixed the same day are listed at the top of this file, not here.

## Open — 2026-10-05 review (fourth full pass)

Findings B1-B26 (B for this pass). Each was checked against the code, the
configs or the files; "possible" means only a test in game settles it.

## Open — 2026-10-04 review (third full pass)

Findings A1–A36 (A for this audit, so they don't clash with the runtime cases'
numbers). Each was checked against the code or the files; "possible" means it
needs a test to confirm. Fixed the same day and taken off this list: A1, A5,
A6, A7, A12, A15, A17, A21, A22 and A26 (see the CHANGELOG; runtime cases
63-72 check them). Fixed 2026-10-05: A28-A34 and A25's container weights
(runtime cases 75-77). Fixed 2026-10-09: A2 and A16; A11 is kept as it was,
under Watch. A36 closed 2026-10-11 (everything committed).

## Also noted — lower priority

#26 and #28 were fixed 2026-10-09 (the list at the top).

## Watch — verified benign, keep in mind

### D2. Unprefixed names on vanilla classes — kept as they are
44 methods and members the mod adds to 8 vanilla classes carry no Geb prefix:
CatchingContextFishingRodAction (24, e.g. GetBaitMultiplier, GetCurrentHour,
GetWeatherCatchMultiplier), PrepareFish (8, e.g. SetupFishRecipe),
ActionDigWorms (3), MissionBase (3, Register*YieldData), MissionServer (3
dump helpers), DayZGame (ConfigSync and PlayPredatorSound, which the RPC
registrations name too) and Worm (BAIT_LIFETIME_SECS); the full list is the
scratchpad's audit6/unprefixed.py output. Another mod adding the same name to the
same class won't compile alongside gebsfish.
Cole chose not to rename them (2026-10-08: "nah dont do the renames"); listed so audits don't re-flag it.

### 3. Seventeen species sit in no bait category
- All invertebrates/shellfish (lobsters, crayfish, snail, clam, jellyfish,
  shrimp…): every bait multiplier stays 1.0 for them.
- Reads as intentional (the preference matrix targets fin fish). If crays are
  ever meant to favor worms/jigs, they need a category row in
  `EnsureCategories()`.
- Note: Shrimp is now itself a *bait* with its own `SeedBait` row (reef/
  tropical 2.5x). That is a bait row, not a fish category — catching the
  Shrimp species is still bait-neutral, unchanged.
- Since 2026-10-18 the seven crayfish are hook bait too, with a `SeedBait` row
  each (bass 2.5x, catfish/bottom 2.3x, walleye 2x): bait rows again, not a
  fish category. None of the 17 is a rod catch (CatchMethod 4 or 6, traps
  only), so the missing category changes no cast unless an admin gives one
  the rod bit (1).

### 4. Rod-holder slots: some the locker's, some cross-mod only
- The `FishingRod` and `ImprovisedFishingRod` overrides add `fishingpole` +
  `fishingrod1`–`fishingrod10` to `inventorySlot[]`. The Fishing Locker defines
  `fishingrod1`–`fishingrod6` for its rod rack (data/locker/config.cpp). Vanilla
  defines none of them, so `fishingpole` and `fishingrod7`–`fishingrod10` are
  cross-mod compat with rod-holder/rack mods and inert without one.
  Intentional; listed so nobody "fixes" it.

### 15. Sea or pond follows vanilla's test — accepted
- The rod, net and spear decide sea or pond with vanilla's `SurfaceIsSea` /
  `SurfaceIsPond` at the aim point (terrain below the current tide), not the
  surface's liquid type, so surf above the tide line can count as a pond and a
  lagoon below sea level as the sea. Kept as vanilla does it (2026-10-02);
  listed so nobody re-flags it.

### E1. Other mods' fish fillet only with a fish.json row of their own — by design
A fish from another mod, even one built on a vanilla or gebsfish fish, is
filleted only when its own class has a fish.json row (Cole 2026-10-09: "remove
filleting fish from other mods"). Listed so nobody adds parent-row lookups
again.

### E4. The jon boat's damage animation sources animate nothing
ShowDamage and HideDamage have no animation in data/vehicles/Model.cfg, so
vanilla Boat_01's SetAnimationPhase calls for them do nothing (HideAntiwater is
wired up, and FoldingEngine tilts the motor on the trailer: TrailerTilt and
TillerTrailerTilt). Harmless until the boat model gets damage parts.

### E8. Hidden aliases lying loose in the world vanish after the second restart — accepted
The world save skips an entity with no Central Economy item profile, and a
scope 1 class can't get one (the types.xml reader ignores it: "Not spawnable.
(Scope is not public?)"). So a geb_Fun*Tackle, geb_Bonita or geb_BonitaFilletMeat lying loose on the
ground loads at the first restart after the update and is gone after the
second, box contents included; ones inside something (tents, barrels, cars,
jon boat decks, inventories, coolers, mounts) stay. Found by the 2026-10-11
review from the decompiled engine. Cole 2026-10-11: leave it (not an
auto-convert, not scope 2 with a types.xml row). The CHANGELOG tells admins to
move such items into something before updating.

### E7. The Bait Bucket takes no gear slots — intended
geb_MinnowBucket's only slot is the Fishing Locker's bucket spot
(`inventorySlot[] = {"GebLockerBucket"}`: kept off belts, stone ovens and
barrels as food). On 3.3.2 it inherited WaterBottle's Belt_Left and DirectCookingA-C
slots, so a bucket stored on a belt or a cooking slot at the update may not
load back. Cole 2026-10-10: as intended.

### A11. The three vanilla maps keep their yield hooks
gebsfish.c's SakhalData, EnochData and ChernarusPlusData InitYieldBank skip
super on purpose: on Livonia and Sakhal super would bring vanilla's own
catches back wherever a config leaves them out (an emptied junk table, a
deleted fish row). The cost: a mod loaded before gebsfish that adds catches to
those maps in its own InitYieldBank loses them; one loaded after keeps them.
Chernarus's hook does what vanilla's base does (ChernarusPlusData has none of
its own); it was deleted 2026-10-09 and put back on Cole's word 2026-10-10.
Deleting the Livonia and Sakhal hooks would hand those maps to
GebRepairYieldBank (client and server lists stay identical).

---

## Compatibility

Deploy the same build to clients and server, then restart/reconnect. The number
of custom recipe registrations changes, the net action payload gains an int, and
(2026-10-01) the rod-fishing action payload gains the cast snapshot (date, time,
rain); mixing old and new peers is unsupported. Keep the same mod load order on
peers.

Custom catch classnames must inherit Inventory_Base, as fish and normal inventory
items do. Invalid or empty result classnames disable preparation rather than
consuming a fish and then attempting an invalid result spawn. A vanilla species
with no row fillets as vanilla does (two fillets); an explicit empty ResultMain
disables that row. Zero MeatMin/MeatMax is allowed and may yield no meat.

Default net catches: minnows, frogs, salamanders and crayfish in fresh water;
shrimp and the four juvenile squid at sea.

## Verification performed

- Read installed DayZ scripts extracted from dta/scripts.pbo with BankRev.
- Matched SpawnItems/PerformRecipe/PrepareAnimal.Do order, recipe ingredient-cache
  inheritance, and ActionBase receive/setup sequencing against those scripts.
- Verified fixed registration membership, bounded counts, live config lookup,
  bonus placement, payload write/read/receive/use, and preservation of earlier fixes.
- Built a temporary script-only PBO with FileBank for a diagnostic launch.
- Diagnostic startup exited twice before script logging with -1073741515
  (0xC0000135, missing DLL dependency). No Enforce compile or gameplay pass claimed.
- 2026-10-01: static comparison against the decompiled build 125372 (vanilla
  scripts, debinarized configs, CE XML, engine natives). No game launched; the
  2026-10-01 fixes have not been compiled or played yet.
- 2026-10-02: same method for the second pass. Configs pass CfgConvert, the
  editor's scripts pass `node --check`, scripts are brace-balanced with no BOM.
  Nothing compiled in game or played yet.

## Required runtime cases

1. On a staging server, run malformed-file preservation tests for all four JSON
   files. Compare bytes/mtime, then repair each file and restart.
2. Force hook rewards; test migration weights and an externally-defined FishingHook.
3. Craft mounts from stacks of 1 and 10 planks; verify saw requirements and wear.
4. Force invalid/valid predator spawns; test warnings with sound off/on.
5. Test all gathering FindChance endpoints 0 and 1, including tool wear.
6. Prepare normal, caviar, and lobster fish repeatedly with 1-2 meat pieces;
   test negative/inverted/huge bounds, 0/0, and the maximum result capacity.
   Check one caviar roll, guaranteed lobster tail, inherited quantity and health.
7. Reorder/delete/add server Species rows, toggle ResultMain, and reconnect.
   Check both ingredient orders (fish+knife and knife+fish), all four vanilla
   recipes, custom catch items, frozen fish, and an invalid output classname.
8. Give the net distinct pond/sea/both entries. Test shoreline sea casts, ponds,
   singleplayer, listen server, and dedicated server. Verify missing/truncated
   action payloads are rejected and no freshwater fallback occurs.
9. (2026-10-01) Regenerate `gebsfish-types.xml` (delete the old one or bump the
   version), merge it, and confirm rods, tackle, coolers and lures appear in the
   world, tackle/worm/bug containers and bait buckets spawn with their
   spawnabletypes cargo, and the fish mount and live insects never spawn loose.
10. (2026-10-01) With food decay on, leave a whole fish (e.g. BlueGill) loose
    and in inventory until it turns Rotten; confirm a cooler and a trophy mount
    keep it fresh. Cook a minnow, frog and salamander on a stick and in a pot and
    confirm Baked/Boiled/Dried are reachable (not straight to Burned).
    (2026-10-05: they go on a fire's cooking and smoking slots since B12,
    but not on a stick: no Shrimp-family creature has the stick's slot, as
    in vanilla.)
11. (2026-10-01) Hook a Shrimp: it should be eaten on a bite, and DebugLogs=1
    should show Shrimp as the bait. Put one in a trap's bait slot.
12. (2026-10-01) Craft and repair the bamboo net from a Netting stack of 3:
    exactly one piece is used each time. Repair a cooler and a tackle box with
    duct tape and with epoxy putty.
13. (2026-10-01) Place a fish mount on sloped ground (floor fallback): it should
    no longer tilt to the slope. Wall placement should be unchanged.
14. (2026-10-01) Bite sync: dedicated server, two clients, DebugLogs=1 on both
    sides. Cast across a dawn/dusk boundary and while rain is building. Each
    cast's "Cast conditions" and "Water temperature this cast" lines should be
    identical in the client and server logs, normal play should never log
    "don't match the server's", and every bite shown should land (unless the
    hook breaks).
15. (2026-10-01) Water temperature: on Chernarus, Livonia and Sakhal, set
    winter and summer dates and cast in fresh water and at sea; check the logged
    temperatures (Chernarus fresh about 9 / 21 C, sea 20 / 26) and that the
    species mix shifts with the season.
16. (2026-10-01) Fish with a bone or wooden hook until one breaks on a bite: the
    log should show the fail-catch predator chance and no treasure roll, the
    rod should still lose health, and the client's RPT should have no
    "GetHealth cannot be called on client" line.
17. (2026-10-01) Containers: a tackle box sitting in a backpack refuses new
    items (vanilla behavior) and still holds its contents after a restart;
    filling the net, a cooler and a worm tin from your hands still works; a
    Wooden Hook fits in tackle boxes.
18. (2026-10-01) Try to fillet a fish on a trophy mount (refused). Give
    TreasureLoot an ammo entry (e.g. Ammo_9x19, 1-30) and a magazine and check
    the round counts. Leave a pulled treasure chest untouched: it should be gone
    after about two hours.
19. (2026-10-01) Add a net catch that isn't on the net's allow-list (e.g.
    Shrimp): a startup warning names it in the Gebs log and the server RPT, and
    with DebugLogs=1 each such catch logs that it dropped at the player's feet.
    It is never in the net, and nothing in the net goes missing after a
    restart.
20. (2026-10-01) Dedicated server: config sync and the predator warning sound
    still reach clients (the RPC registration moved), and the RPT shows no
    missing-addon warnings for gebsfish.
21. (2026-10-01) Eat raw and burned mod fillets, lobster and crab: food
    poisoning should be possible and the stomach should fill like vanilla raw
    fish. Wear the fishing gloves in a toxic zone: they should give no hand
    protection.
22. (2026-10-02) Fish mount placement: aim at the sky, at a wall 3+ m away and
    at a wall within reach; only the last turns green, and the plaque never
    hangs in mid-air (first and third person). Hang one about 2.3 m up a wall.
    The deploy animation is the two-handed one, with no prone drink and no
    "check ... behavior" line in the script log.
23. (2026-10-02) Sakhal: snares in fields and forest catch only rabbits and
    foxes. Chernarus and Livonia are unchanged.
24. (2026-10-02) Regenerate `gebsfish-types.xml`: gear lifetime is 14400; a
    stocked cooler dropped outside a base is still there after 3 hours.
25. (2026-10-02) Craft a fish mount from a fence's planks or a gate's wire
    (refused) and from loose ones (works); craft a bamboo net with a long stick
    from a shelter frame (refused) and from your shoulder slot (works).
26. (2026-10-02) Fillet a Lake Trout a few times: red caviar at the caviar
    chance.
27. (2026-10-02) Spot-check the corrected translations in game: the Simplified
    Chinese Chinook and Sockeye names, the four renamed lures, Spotted Bass and
    Lake Sturgeon in two or three languages.
28. (2026-10-02) Config editor: fillet counts stop at 10 and the maximum
    follows the minimum. In the "What will bite?" tab, set a staging server's
    conditions (map, date, hour, rain, bait) and compare its odds with a few
    hundred DebugLogs=1 casts.
29. (2026-10-02) Main menu: start the game with no `Gebs` folder in the
    profile and stay at the menu — no `general/bait/junk/fish.json` and no
    `logs` folder appear. Start an offline game with a
    customized fish.json: it's used. Join a server: fishing works once the
    server's config arrives, and leaving to the menu and joining another server
    uses the new server's config.
30. (2026-10-02) Dig bugs with the bug catcher: from standing, the character
    crouches and digs; standing up mid-dig cancels it; the first dig after a
    restart completes, from standing and from crouching.
31. (2026-10-02) Predators: set a predator's MinCount/MaxCount to 50/50 and a
    fishing chance of 1. One cast brings 10; keep casting and the count stops
    at 30 alive (DebugLogs=1 logs "Predator cap reached"). Walk more than
    150 m away for 15 minutes: they're gone. Stay close: they stay. Killed ones
    stay as corpses.
32. (2026-10-02) Live bait: drop a worm on the ground and keep one in your
    pockets; both are ruined after about 90 minutes. A worm in a worm
    container or a cooler keeps its health; a rubber worm never changes.
33. (2026-10-02) Add a Rusty Crayfish to the net's catch table: no startup
    warning, and the catch lands in the net. A Bait Bucket takes a clam, a
    snail and a starfish.
34. (2026-10-02) Translations: in three or four languages (including Chinese
    and Japanese), inspect the bluegill, sauger, walleye, a muskellunge, a
    tackle box, an in-line spinner, a cap and a T-shirt. Names and
    descriptions agree, multi-paragraph descriptions keep their breaks, and
    nothing renders as boxes or blanks.
35. (2026-10-02) Chat language: dedicated server in English, a client set to
    another language (e.g. German). Trigger a predator spawn with the chat
    warning on, and force a treasure catch (Chance 1): both chat lines show in
    the client's language, not English and not a raw "#STR_" key.
36. (2026-10-02) Junk share: start a server with an old `junk.json` (no
    `JunkShare`): the file gains `JunkShare` 0.1 and the new help text. With
    DebugLogs=1, cast at sea on Sakhal and on a Chernarus pond: each cast logs
    "Junk: 25 entries at weight ... (JunkShare 0.1, ...)", and over a hundred
    catches about 1 in 10 is junk on both. Set `JunkShare` to 0: no junk at
    all; to 0.5: about half.
37. (2026-10-02) Custom maps: on a map gebsfish.c doesn't hook whose world
    data clears the catch list (check Sahrani, Artseinen or MelkartV2), the
    server and client logs show "<map>Data left the mod's yields out of its
    catch list", rod catches include gebsfish species, and a snare catch plays
    its sound on the client with no script error. Deadfall still works through
    its own hook, with or without THC GebsFishingFix loaded. On Namalsk,
    snares catch only rabbits and foxes. On Sakhal with Ice Fishing
    loaded and DebugLogs 2, the startup yield dump lists Carp as a
    geb_YieldFishGeneric, not a YieldItemCarp.
39. (2026-10-02) Config folder: start a server whose profile has no `Gebs`
    folder, with DebugLogs 0: general, bait, junk and fish.json are written.
    Make one of them read-only and change a setting that triggers a save: the
    log says the file "could not be written" and why.
40. (2026-10-02) Mount hologram: start placing the fish mount, then jump,
    walk into deep water or climb a ladder: the hologram closes, as a tent's
    does.
41. (2026-10-02) Bait Bucket: it spawns with water. It won't go into a
    cooler, onto a stone oven's cooking slots, or onto a closed barrel's.
42. (2026-10-02) Snow: on Sakhal with DebugLogs 1, cast during snowfall above
    0.3: the "Cast conditions" line shows snow=..., and species with a
    RainMultiplier get it (StormMultiplier above 0.7).
43. (2026-10-02) Predators: with a short MinRadius/MaxRadius, trigger spawns
    beside a bridge and among rocks: they appear on top, not underneath or
    inside, and behave like normal wildlife.
44. (2026-10-02) Spear fishing: with an Improvised Spear (bone- and
    stone-tipped) in hand, aim at water within 3 m and under 1 m deep: "Spear fish!"
    shows; deeper water doesn't. The animation plays and ends (no hang),
    about 1 stab in 7 drops a catch at your feet (15%, a fish every 40
    seconds or so), and each stab costs the spear about 3 health.
    `Enable` 0 removes the prompt; the config editor shows the section.
45. (2026-10-02) Fish-knife speed: on a dedicated server, two players fillet
    back to back, one with a gebsfish knife and one with a vanilla knife, then
    swap. Each fillet takes its own knife's time, and nobody is left in the
    animation after the fillets drop.
38. (2026-10-02) Item text: in English and two or three other languages,
    inspect the angelfish (now the semicircle angelfish), redbreast sunfish, lake
    sturgeon, yellow caviar (pike roe), Neosho bass and smallmouth bass, and
    the leopard shark (no "too heavy to carry" at the end). The
    Pacific bonito, yellowtail snapper and in-line spinners show their new
    English names, and so do the Pacific bonito and yellowtail snapper fillets.
46. (2026-10-03) Damage looks: lower the health (a weapon, or `SetHealth01` in
    a debug console) of a tackle box, cooler, the Bait Bucket, a lure of each
    kind, a fish knife, the fish mount, a few fish and a crayfish, and hit the
    jon boat's motor and a float. Worn looks pristine; damaged shows scratches
    and grime; ruined looks wrecked. Each muskie and crayfish variant keeps its
    own colors when damaged. At full health, check the Fathead Minnow,
    Flathead Catfish and Blue Jellyfish (they now have a material), the Bowfin,
    the Redbreast Sunfish and the Purple Crankbait look right, and that placing
    the mount still shows the green/red hologram. The PBO must include the
    new `*_damage.rvmat` / `*_destruct.rvmat` files and the new materials.
47. (2026-10-03) Hook from a fish: with `HookFromFishChance` at 1, fillet a
    few fish while carrying a worm container, bug catcher and bait bucket with
    free space. Each hook drops on the ground beside you with the fillets, at
    a health level inside its pool entry's range, and none goes into a bag.
48. (2026-10-03) Animations: fillet a mod fish with the fish in your hands and
    a fish knife on the ground: the skinning animation plays and the fish is
    hidden. Use the bamboo net standing, right after a restart: you crouch,
    the net animation plays through, and a second and third net also start
    crouched (never standing).
49. (2026-10-03) Cooked and rotten looks: bake, boil, dry and burn an American
    and a European lobster tail and claw, king crab legs and snow crab legs.
    Baked and boiled look red-orange, dried dull brown-red, burned charred.
    Let a few whole fish (a walleye, a muskie, the alligator gar, the Pacific
    cod), a whole lobster, a crab part and a Fathead Minnow rot: gray-green
    mold appears and the texture underneath stays; the gar's teeth stay
    clean. Also lower a rotten fish's health below half: if the damage look
    replaces the mold, the two share the material swap (expected trade-off,
    not a crash). Check a rotten one at full health too (B8): if it still
    looks fresh, the damage materials win over the rotten one.
50. (2026-10-03) Fillets: fillet a walleye, a rainbow trout and a sockeye salmon.
    The fillets have vanilla's walleye/steelhead shapes, sit right in hands,
    in inventory and on the ground, and bake, boil, dry, burn and rot with
    vanilla's looks for those fillets. Fillet a bass, a tuna and a flounder:
    raw meat is translucent pinkish-white with white membranes (not
    paper-white, which is how cooked fish looks), deep red with white
    sinew, and translucent white; lay a few raw mod fillets beside a
    vanilla raw fillet: about as bright. Check the leopard shark
    (saddles with paler centers, spots, gill slits, fine rough skin up close;
    fin undersides pale) and the cherry salmon (real scales and fin rays, dark
    back, silver sides, rosy band, wet sheen) whole, damaged, rotten and as
    fillets, in hands, in inventory and on the ground. Same for the largemouth
    and smallmouth bass (fins cut cleanly with no dark rim, also from a
    distance; the smallmouth's eye red) and the hairtail (silver all over,
    pale dorsal fin; check it isn't see-through or flickering; in daylight
    a soft silver reflection along its body in smooth sheens, its skin
    pattern still showing, not crumpled like foil and not a mirror; in
    Buldozer it reflects Buldozer's purple-blue backdrop, so judge it in
    game too; its raw fillet's skin side the same, meat side only wet,
    cooked fillets dull). The yellowfin tuna from above, the side and the
    front: a very dark navy back (no gray or violet chrome, no crumpled
    edges), silver sides and head without a lavender cast. Also the
    Siamese tigerfish (gold, brown-black bars running over the back and
    under the chin) and the redhead cichlid (red head and throat, the eyes
    as photographed, sitting cleanly in its socket): look at both from the
    front, above and below too, and close at the eyes, for
    streaks, seams or odd colors. Whole and as fillets. The bluegill the same
    way (pectoral fins see-through, no white fringe on the fins). The great
    white shark, crabs, lobster claws, blue tang, sculpin, blood clam, gar,
    basses, walleye, sauger, trout, crayfish, tackle box, spinner, net and
    knife: lighting even on both sides of the body, no line along the belly
    or along other seams, near and at a distance. The blue marlin from every
    side (navy back, silver sides with pale bars, white belly, dark fins and
    bill; the wrist darkens smoothly into the tail, no white band against the
    tail fin), whole and as a fillet. The angel shark from above and below
    (sandy marbled back with small pale and dark spots, no repeating
    pattern; eyes and spiracles on top of the head; white underside with the
    mouth, gill slits and vent), whole, damaged, rotten and as a fillet.
    The southern flounder close at the head: two round golden-bronze eyes on
    the eye bulges, from the side, the front and above; the blind-side
    pectoral fin pale. Fillets: look along a few fillets' cut edges (flounder,
    angel shark, great white, tigerfish, wrasse, mahi-mahi, yellowtail
    snapper, tuna): meat-colored, no cyan or green line. The hammerhead
    from every side and close at the hammer's tips: bronze-gray back, white
    belly and hammer underside, gill slits, and real eyes with a golden iris
    (not a pale or patterned ball), also from a distance (lower detail
    levels); whole, damaged, rotten and as a fillet. Its model's eye UVs
    were remapped: open it in Object Builder once to be sure it loads. The
    flathead catfish up close: dark brown mottling on the back and sides,
    olive-brown fins, dark barbels paling to the tips with pale chin barbels,
    wet slimy sheen, fine skin grain, no black
    wedges on the pectoral or pelvic fins, no line across the throat; whole,
    damaged, rotten and as a fillet. The walleye and sauger close at the
    mouth (a dark line, nothing see-through) and the bowfin's jaw (pale, no
    red stripe). Relief and sheen on every fish, crustacean and shellfish:
    in daylight and at night, near and far, scales and shell ridges should
    read as raised (not dented) with the light from any side, the skin wet
    but not chrome; the redbreast sunfish looks like itself, not a bluegill.
    The mussel: smooth glossy blue-black shell with no squares or facets,
    pearly inside, orange meat with a dark edge; its model's normals were
    smoothed and the meat given a material, so open it in Object Builder once.
    The Pacific cod has a new model: check it held in one hand (the carp
    hold), lying on the ground on its side (no fins sunk into the ground),
    its inventory icon, at a distance (detail levels 1 and 2), and whole,
    damaged, ruined, rotten and burnt; open pacificcod.p3d in Object Builder
    once. The rougheye rockfish: red pectoral
    fins filling their sculpted shape, a pink-red body (no yellow), a pale
    pink underside. The bonito: silver-white belly (not lavender), a dark
    steel-blue striped back, no cyan streak. The sockeye, striped bass and
    white bass from the front, above and below: no stretched streaks.
    The angelfish from every side and close at the head: brownish green
    with a blue spot on each scale, navy toward the tail, a yellowish face
    with a blue line round the gill cover, a blue-ringed eye, blue edges on
    the dorsal, anal and tail fins, yellow pectoral fins, dark pelvic fins
    edged in blue; no seam along the back or belly; whole, damaged, rotten
    and as a fillet (skin side olive to navy with blue spots).
51. (2026-10-04) Relief maps: every `_normals` map is now stored pre-corrected
    for the game (it reads them as color images through the sRGB curve).
    The sauger, yellowfin tuna and great white were checked in Buldozer: no
    light/dark breaks at texture seams. Look at a handful of others the same
    way (Object Builder + Buldozer, zoomed in and turned round): a bass, a
    trout, the pike, a crayfish, the lobster, the hammerhead, the angelfish,
    the hairtail, a lure, the tackle box, the fish knife and the jon boat
    motor and hull on all five boats (each skin and motor color has its own
    relief map and materials now: seams, deck ribs and edges should catch
    the light, the camo should not look raised; damage a boat's hull, floats
    and engine and check each part shows the worn look in its own color):
    no edge where texture pieces meet, no side of a fish darker than
    the other, relief that reads as bumps (scales, rays, gill covers), not as
    a tilt. The sauger also has a new body mapping: check it loads, no fin or
    gill cover has a hole, the eyes, mouth and fins look as before and the
    pattern runs on across the middle.
52. (2026-10-04) Bamboo Fishing Net: new model (pole, hoop, lashing, net bag)
    and textures. Open data/tools/bamboofishingnet.p3d in Object Builder +
    Buldozer: the pole straight with thin node rings, the hoop round, the
    twine lashing where they meet, the net see-through with knots and no dark
    fringe round the twine, the far side of the bag showing through the near
    side. In game: it sits in the hands where it did, the net fades to a haze
    at a distance rather than turning solid or vanishing, and when damaged
    the bamboo and the net both show wear. The physics shape (geometry LOD)
    was left as it was and covers only the middle of the handle: drop the
    net and see whether the hoop or the bag sinks into the ground.
53. (2026-10-04) Bug Catcher: new model (mesh tube, yellow caps, funnel and
    stopper) and textures, files renamed bugcontainer.* -> bugcatcher.*. Open
    data/tackle/bugcatcher.p3d in Object Builder + Buldozer: the mesh
    see-through with the far side and the caps' insides showing, the caps'
    grip ribs and plastic grain catching the light, both detail levels. In
    game: it sits in the hands where it did, the mesh reads as a dark haze at
    a distance, damaged and ruined show on the caps and the mesh. Its physics
    shape (geometry LOD) was left as it was: a box round the old tube, so the
    caps reach a few mm past it on one side.
54. (2026-10-04) Lure relief maps: the Curly Tail Jigs (all four colors),
    Spoon Lures and Squarebill now have relief maps; in Buldozer they should
    read as fine surface detail (flakes, scales, eyes), not bumps. The spoon
    lures' hook, split ring and eyelets are plain steel in all four colors
    now (in game they used to take the lure's texture).
55. (2026-10-04) Fish knife: new model, textures and a chrome blade. Open
    data/tools/fishknife.p3d in Object Builder + Buldozer: the blade should
    reflect like a mirror (Buldozer tints reflections with its purple-blue
    backdrop), flat and clean rather than crumpled; the handle's chevron grip,
    black finger guard and rounded butt. In game, in all ten colors: first
    person (LOD 1100) and third person, the hand still closes round the
    handle (now 17.5 mm thick like the hunting knife's), the blade is chrome
    outdoors, damaged and ruined show on the handle and the blade.
56. (2026-10-04) Creatures: in Object Builder + Buldozer step through the
    detail levels of data/tackle/grasshopper.p3d and fieldcricket.p3d (legs
    and antennae at every distance, no holes), data/fish/redsalamander.p3d
    (straight, feet on the ground, gentler skin relief) and
    americanbullfrog.p3d (smooth, no white rim, pale belly). In game: hold
    each, put one on a hook, drop one: nothing floats or sinks oddly (the
    salamander is longer now: 166 mm, was 142).
57. (2026-10-04) Large tackle box: new textures in all eleven colors after a
    closed three-drawer box (cream lid, smoky top cover, smoky front panel
    over cream drawers, smoky side door, darker latches and handle) and a
    repaired model (holes closed, inside-out faces turned, stray texture
    patches gone). In game check a few colors: the top cover and front
    panel should read as smoky clear plastic, not chrome; damaged and
    ruined show plastic wear; the detail levels hold up at a distance; the
    box still sits right on the jon boat deck and in the hands.
58. (2026-10-04) Small tackle box: new textures (blue see-through lids with
    the tray's compartments showing, gray tray, blue/gray hinges and latch)
    and a repaired model (cracks in the bottom lid closed, hinge and latch
    faces turned, normals redone so the gray sides are smooth, not
    crumpled). Open data/tackle/smalltackle.p3d in Object Builder + Buldozer:
    both lids, the hinges and the latch, no light through the bottom lid.
    In game: it still sits right in the hands, on the ground and on the jon
    boat deck, and opens with its 12 slots. Both lids are blue all round,
    their end walls by the hang loop included (they were gray there).
59. (2026-10-04) Four new fish knives (Lime, Light Blue, Camouflage,
    Brown): after the mod writes its types.xml / cfgspawnabletypes.xml
    again, each spawns (and in fishing shirts' cargo), fillets a fish with
    the knife staying in the hands, and the handle shows its color (the
    camo a woodland pattern). Their names in a few languages. The Bug
    Catcher's caps are yellow now (were orange). The Green knife's handle
    is now the green cooler's dark green (was a light mint): beside a green
    cooler in Buldozer or in game, the two should read as the same green.
    The Yellow knife and the Yellow Cooler are now the Yellow Tackle Box's
    golden yellow (were a greenish lemon and a mustard): the three together.
60. (2026-10-04) Fish looks: the mahi-mahi's toned-down gold and softer
    relief, and the northern snakehead's new eyes (dark amber iris, black
    pupil). In Object Builder + Buldozer and in hand.
61. (2026-10-04) The four Fun tackle boxes are removed (they were the Green,
    Purple, Red and Yellow Tackle Box under a second class name). After the
    update the server log has no errors about geb_Fun* classes, and the
    generated types.xml and cfgspawnabletypes.xml list fourteen large tackle
    boxes. A test server that already wrote its 3.3.3 files (in the
    profile's Gebs/mpmissions folder) keeps them until they are deleted, so
    delete them once to see the new lists (and the four new knives).
62. (2026-10-04) Pacific Bonito (was Bonito; classes geb_Bonita and
    geb_BonitaFilletMeat renamed geb_PacificBonito and
    geb_PacificBonitoFilletMeat, files pacificbonito.*, keys
    str_fish_pacificbonito*): a new model and skin. Open
    data/fish/pacificbonito.p3d in Object Builder + Buldozer: the stripes,
    the spiny first dorsal fin, the finlets, the forked tail and its join
    with the stalk, the eye. In game it sits in the hands as before and
    fillets into Pacific Bonito Fillets. TRANSLATIONS TO DO: only English
    says Pacific Bonito; the other 12 languages still name a plain bonito
    (and 狐鰹 / ハガツオ are the striped bonito). A test server's 3.3.3
    fish.json and bait.json still say geb_Bonita: rename it there, or let
    the files be written fresh.
63. (2026-10-04) Bamboo net repair: a Worn net offers no repair; a Damaged
    net repairs to Worn with one Netting, and holding the key takes no more.
64. (2026-10-04) Emptied lists: set "Predators": [] in general.json and
    "Junk": [] in junk.json, change each file's ConfigVersion to 3.3.2 and
    restart: both stay empty. Delete one row from a list that still has
    entries: it comes back. Empty HookFromFishCatches: it refills.
65. (2026-10-04) Lake Sturgeon: a rotten one shows the mold look.
66. (2026-10-04) Jon boats: after the XML is written again (#61),
    types.xml and cfgspawnabletypes.xml list the six jon boats; spawn one,
    restart, it is still there, and the RPT has no CE type warnings.
67. (2026-10-04) Spear fishing: about 1 stab in 7 catches (a fish every
    40 seconds or so), a stab costs the spear about 3 health. A test server that
    already wrote SpearFishingSettings keeps FindChance 0.4 until edited
    (existing values are never overwritten).
68. (2026-10-04) Coolers: a fish in a cooler chills over a few minutes and
    freezes later, as before (the cooling now runs on the CE item update).
69. (2026-10-04) Cooked looks: bake, boil, dry, burn and let rot a bullfrog,
    red salamander, blood clam, mussel (its inside changes, the shell stays),
    black devil snail, starfish, blue jellyfish and fathead minnow: each
    stage looks different.
70. (2026-10-04) Chinook: a rotten chinook is rotten all over.
71. (2026-10-04) Renamed textures: the four Old tackle boxes and all five
    jon boat colors (hull and motor) show their textures in Object Builder,
    Buldozer and in game.
72. (2026-10-04) Water barrel: a whole fish and a minnow in a vanilla barrel
    at least half full of water don't rot; under half full, or in a box
    inside the barrel, they rot as usual; a worm in the barrel still dies.
73. (2026-10-04) Trap baitfish as bait: a Bitterlings and a Sardines each go on
    a rod's hook, a cast with one gets bites, and the bait is used up on a
    catch like the shrimp. bait.json has a Bitterlings and a Sardines row (a
    3.3.2 file gains them on the update; one already written at 3.3.3 keeps
    its rows until deleted). Both go in the Bait Bucket and don't rot there.
74. (2026-10-04) Jon boats at boat spawn points: after a start,
    $profile:Gebs/mpmissions/gebsfish-events.xml has the VehicleBoat event
    with the six jon boats (max 1 each) and nominal/max six above the
    mission's db/events.xml (Chernarus 22/29). Copy it to the mission's
    gebsfish folder, register it in cfgeconomycore.xml next to the types
    file, wipe the storage: jon boats appear at vanilla boat positions, no
    more than one per color, the vanilla boats are as many as before, and
    the RPT has no [CE][DE] error for VehicleBoat. On a map without a boat
    event the file has no event in it. The file repeats the event's flags
    line: wreck a jon boat and a vanilla boat, and both are still cleaned up
    (remove_damaged) and spawn again.
75. (2026-10-05) Container weights: empty, a Large tackle box weighs 4.5 kg,
    an Old one 1.4 kg, the small one 110 g, the Bait Bucket 2.9 kg (3.9 kg
    full of water); a cooler still 1.2 kg.
76. (2026-10-05) junk.json help text: a junk.json written by 3.3.2 has, after
    the update, the new CatchProbInfo text on every Junk and ContainerJunk
    entry. One already written at 3.3.3 keeps its text until deleted.
77. (2026-10-05) Config editor: a species description with quotes or
    apostrophes shows them as typed; raising TempMin above Optimal raises
    Optimal (and TempMax) with it; TempMax can't go below Optimal, and
    Optimal stays between the two.
78. (2026-10-05) Spear predators: with SpearFishingSettings'
    PredatorSpawnChance set to 1 for the test, stabs that miss draw no
    predator and a stab that lands a fish draws one; at the default 0.01,
    about one per 100 fish.
79. (2026-10-05) Ruined containers: ruin a cooler (its fish stop chilling
    and rot), a Worm Container and a Bug Catcher (a worm in each starts
    dying), a Bait Bucket (its minnow rots) and a water barrel (its fish
    rots); undamaged ones keep working.
80. (2026-10-05) Live bait and food decay: with FoodDecay 0 in globals.xml a
    loose worm doesn't age; with 2 it dies in about 45 minutes.
81. (2026-10-05) Bug Catcher: a successful dig puts the bug into the catcher
    in hand; with the catcher full it lands where you dug.
82. (2026-10-05) Tackle boxes: a shrimp, a bitterling and a sardine go into a
    small, a large and an Old tackle box; a crayfish, a clam and a jellyfish
    are still refused; a minnow still goes in.
83. (2026-10-05) Fire cooking: a minnow, a frog and a salamander go on a
    fireplace's direct-cooking and smoking slots and bake or dry there.
84. (2026-10-05) Bait Bucket water: drain the bucket into a bottle, fill the
    bottle at a pond and pour it back into the bucket; the same with well
    and rain water.
85. (2026-10-05) Fishing shirts on the ground and in a tent or the inventory
    show their color (purple is purple) and their fish print on the folded
    front. Worn shirts and caps show the new prints (tigerfish, severum, red
    swamp crayfish, pike) and the smaller logo, upright on the cap's front.
86. (2026-10-05) Fishing raincoats, all ten: worn, the Gebsfish logo sits on
    the chest beside the zip and reads the right way round; on the ground and
    in the inventory the folded coat shows its color and the logo; rain,
    warmth, cargo and the damaged and ruined looks are vanilla's; they spawn
    with empty pockets.
87. (2026-10-05) Fishing wellies, all ten: the logo on the outer side below
    the rim where vanilla's badge was, "GEBSFISH" on the sole plate; no
    vanilla color anywhere on male or female characters (openings too).
88. (2026-10-05) The new hats, shirts (each with its fish on the back) and
    rods in orange, yellow, brown, light blue, lime and pink, gloves in all
    ten colors, and the Pink Fish Knife: they spawn, look right worn, on the
    ground and in hand; the rods cast and repair like the others; the pink
    knife fillets; every glove goes into the tackle boxes.
89. (2026-10-05) Side by side in daylight each color is one shade on every
    item: hats, shirts, raincoats, wellies, gloves, rods, knives, coolers and
    the large tackle box of that color (green: the green cooler's, the green
    tackle box included). Bright colors are much brighter than vanilla's
    fabrics; say if any glow.
90. (2026-10-05) Loot: the generated types.xml has each of the 84 fishing
    clothes at nominal 1, min 1 and the eighteen rods at 1/1 (18 in all);
    cfgspawnabletypes gives only the shirts pocket loot.
91. (2026-10-05) Fishing gloves: worn, the palm, fingers and fingertips are
    black textured rubber and the back and cuff a colored knit, on male and
    female characters; damaged and ruined gloves show wear (their own
    material's copies, RefTexsMats on vanilla's nbc_gloves material).
92. (2026-10-05) Fish mounts: craft the small, medium and large mount from a
    stack of 10 planks and a wire with a hacksaw on you (1, 3 and 6 planks
    taken; refused without the saw). Hang each on a wall (white ghost, then
    flat on the wall) and stand each on the floor with no wall in reach (it
    should stand on its bottom edge, not half sunk). The large one only goes
    in your hands and uses the heavy deploy animation; the medium fits a big
    backpack. The damaged and ruined looks show on each.
93. (2026-10-05) Mount poses: on the small mount a bluegill, a largemouth bass,
    an American lobster, a starfish, a red salamander and a shrimp; on the
    medium a pike, a king crab and a hairtail; on the large the blue marlin,
    the great white and the angel shark. Each hangs upright and side-on, its
    head to the viewer's right and its good side out, centered above the
    nameplate with its back just clear of the board. A fish facing left or
    showing the wall its good side means the engine turns the other way:
    name the species (the turns in tools/build_mount_poses.py follow
    vanilla's sedan trunk and doors).
94. (2026-10-05) Mount sizes: the small mount refuses a pike and a crab, the
    small and medium a marlin and a shark, and any mount takes a bass. A
    mounted fish keeps its pose after a restart and for a player who arrives
    later. A mount placed before this update (same class) is the new small
    plaque, its fish posed.
95. (2026-10-05) Vanilla catches on the small mount: a carp, a mackerel, a
    walleye pollock and a steelhead trout each mount, hang side-on with the
    head to the right, centered above the nameplate, and stay fresh; none can
    be filleted off the mount.
96. (2026-10-05) Legacy trophies: on a save from 3.3.2 with a pike and a
    bass each on a Wooden Fish Mount, update and restart: both mounts are
    small plaques; the pike can be dragged off (too big for it) and hung on
    a medium mount, where it can't be taken off again; the bass can't be
    taken off at all.
97. (2026-10-05) Hold an empty small mount, look at a bluegill on the ground
    and press F: the bluegill goes into your cargo, not onto the board. A
    board in hands or in a backpack refuses a fish dragged onto it; hung on a
    wall or set on the floor it takes one from the vicinity. A mount lying
    ruined on the ground refuses a fish.
98. (2026-10-05) Floor placement of the large mount: aim at the floor of a
    doorway, through a parked car and into a tent; note whether the hologram
    goes green (C2).
99. (2026-10-05) Ruin a cooler while carrying it with a frozen fish inside,
    then set it down: the fish thaws and later rots (before the fix it stayed
    frozen and fresh).
100. (2026-10-05) A damaged Bamboo Fishing Net offers no repair with a Sewing
    Kit, and Netting still repairs it to Worn (not with
    RepairBambooFishingNet off). The generated gebsfish-types.xml has the 84
    fishing clothes under `<category name="clothes"/>` and every other gear
    item under "tools"; after a wipe the clothes turn up on clothing spots.
101. (2026-10-05) In fish.json rename the bluegill's row to "geb_bluegill"
    and restart: a caught bluegill fillets with that row's MeatMin/MeatMax,
    bait still favors it, and the log shows no duplicate-row error (the
    version merge doesn't add "geb_BlueGill" again). Each of the ten fishing
    gloves still goes into the small and the large tackle box.
102. (2026-10-05) The four medium tackle boxes, the European crayfish, the
    great white and the snow crab look as before up close and at a distance
    (no dark rims along texture seams), now that their textures carry no
    alpha; the bowfin's, brook trout's and walleye's fins keep their cut-out
    outlines (the walleye's spiny dorsal fin shows gaps between the spines).
103. (2026-10-06) Fish weights: a full angelfish, northern pike, yellowfin
    tuna and great white show 11 kg, 23 kg, 3 kg and 2,500 kg in the inventory
    (the inspect text rounds), a red salamander under 0.25 kg and a crayfish
    50 g; eating half of the pike leaves it at about 13 kg. Holding the pike
    shrinks the stamina bar by about 40 points (1.75 a kg past 6 kg of load);
    holding the great white shrinks it to the minimum: no sprinting, jumping,
    vaulting or climbing, but jogging still works. Nothing else about them
    changed (fillets, mount size, bait).
104. (2026-10-06, the never-run tests of the retired FILEGEN_UPGRADE_PLAN.md,
    rewritten for today's behavior) Config upgrade path on a local server:
    a. Put a pre-3.3 profile (fishingsettings.json, Fish/Logs/ and
       extras/mpmissions/, with a subfolder inside it) into $profile:Gebs and
       start: the files land in Gebs/gebs_oldfiles/, the four JSON files
       generate, the log shows Migrate lines, and the subfolder stays put with
       no "Could not copy" line (A19); folders the sweep emptied are removed.
    b. In a current fish.json delete one species, change another's
       CatchProbability and set ConfigVersion to "3.2"; restart: the deleted
       species is back with its defaults, the edited value is untouched and the
       version is restamped.
    c. Restart again at the same version: all four files are byte-identical.
    d. In bait.json delete one bait row and one fish preference and set an old
       version: both come back, tuned multipliers untouched.
    e. Remove one entry from junk.json and one from a general.json array, old
       version: both are restored.
105. (2026-10-06) Startup row checks (A8, A20): add a net catch row without
    "Environment" (or with 0), a treasure container with "MaxItems": 0, a
    predator row with "MaxCount": 0 and a fish.json species with a misspelled
    Classname; restart: the log names each with its row number, classname and
    what it will do; the files are unchanged and everything else works.
106. (2026-10-06) Jon boat after its Model.cfg cleanup: in Buldozer and in
    game it steers (the motor turns), the propeller spins, the anti-water
    plane hides as before, and all five skins look as before; nothing folds
    (nothing ever did).
107. (2026-10-06) Bonito rename (A3): start with a 3.3.2 fish.json whose
    geb_Bonita row has a tuned CatchProbability and a bait.json with geb_Bonita
    preferences: the log says both were renamed, the files now name
    geb_PacificBonito with the tuned values, and no "Skipping fish.json Species
    row" error appears. With Cole's test profile (both rows present) the old row
    is dropped instead.
108. (2026-10-06) Packaging (A4, A27): rebuild the PBO with AddonBuilder and
    list it (BankRev or PBO Manager): data/sounds/*.ogg are inside;
    Workbench/, tools/*_manifest.json and tools/vanilla_mount_poses.json are
    not, and data/tools plus the two script folders called tools still are. In
    game, a predator spawn plays the warning sound for players within
    PredatorWarningSoundRadius (50 m) and not beyond it.
109. (2026-10-06) Yellow Crankbait lip (A23): up close in hands and on the
    ground, the clear lip reads as smooth clear plastic (no body relief or
    sheen across it), as on the Purple Crankbait, also when damaged and ruined.
165. (2026-10-18) Crayfish as hook bait (data/fish/config.cpp
    geb_Crayfish_Base, the seven crayfish rows in gebsfishConfig.c's
    SeedDefaultPreferences, the tackle boxes' lists in containers.c). A fresh
    bait.json has a row for each of the seven crayfish; a 4.0.0 one gains them
    on 4.0.1's first start (the log: "bait.json: added 7 new default bait rows
    ... '4.0.0' -> '4.0.1'"), and its other rows keep their values. Put each
    crayfish on a Hook and a Bone Hook on a rod: it attaches, and it sits on
    the hook sensibly in the hand, on the ground and cast (its loose model, as
    for the shrimp and sardines). It can't go in a trap's bait slot. Its
    description ends with the bait tip (bass, then catfish and walleye) in
    each language. Cast in fresh water with DebugLogs=1: the log names the
    crayfish as the bait, bass, catfish and walleye weigh x2.5, x2.3 and x2
    and panfish x0.5, and a bite eats it like a shrimp. A crayfish goes into
    the small, large and old tackle boxes; a clam, mussel, snail, starfish or
    jellyfish still goes into none of them, nor on a hook.
164. (2026-10-14) Net catches: in a pond the bamboo net brings up minnows,
    bullfrogs, salamanders and now crayfish (about a quarter of catches); at
    sea, shrimp and juvenile bait squid instead of nothing. All land in the
    net's cargo (no startup warning about unplaceable net catches); vanilla
    Shrimp goes in but a snail or clam (built on Shrimp) is still refused.
    An existing general.json gains the eleven rows after a version bump.
163. (2026-10-13) Fishing Locker (new): craft it from a full stack of 10 planks
    plus 20 nails with a hammer or hatchet on you (12 until 2026-10-14: planks
    stack to 10, so it could never be crafted) (refused without one, or with
    CraftFishingLocker 0); it lands on the ground. Carry it in two hands and
    place it (white hologram, open front facing you, upright on a slope).
    Fill every spot from the inventory: six rods (vanilla, improvised and the
    mod's) stand in the rack with their reels out; hat and gloves on the left
    shelf; raincoat, shirt and vest hang from the pegs; wellies, a large tackle
    box and the Bait Bucket on the floor; a medium or small tackle box, a cooler
    and a worm container or bug catcher on the shelf above, each sitting on its
    shelf (not floating, not sunk); any backpack hangs flat against the right
    side; a small fish trap and a fish net trap sit on the roof. Vanilla
    clothes, other boxes and a set trap are refused. A second player sees the
    same placement, and so does everyone after a restart (the bones are set on
    both sides from each item's loot box). Check the slot names and ghost icons,
    the cargo (10x5), that it can't be picked up with anything in or on it, its
    damaged and ruined looks, and that ruining it spills the contents.
162. (2026-10-14) Old tackle boxes in the hand (data/tackle/mediumtackle.p3d moved
    4.4 cm down, 0.4 cm and 3.4 cm sideways, so its handle bar sits where the
    large tackle box's does: the hand grips the origin). Pick one up: the hand
    closes around the handle's middle, not on the lid beside it. On the ground
    it lies as before; on a jon boat deck slot it sits 4 cm lower than before
    (closer to the deck it floated over); the locker shelf fits it from its
    loot box as always. Compare with the large tackle box in the hand.
161. (2026-10-14) Fish Tank Stand recipe (geb_craftfishtankstand.c, a subclass of
    the Fishing Locker's recipe, which now takes its amounts from methods). With a
    hammer or hatchet on you, 8 planks + 16 nails make the stand on the ground
    ("Craft Fish Tank Stand" in every language); without a tool, or with
    CraftFishTankStand 0 in general.json, no recipe. An existing general.json gets
    CraftFishTankStand 1 added at start. The locker's recipe still takes 10 + 20.
    The stand's description ends with how it's built. Its types.xml row becomes
    crafted="1" once gebsfish-types.xml is written again.
160. (2026-10-14) Fish drying rack kit (data/tools/config.cpp, geb_fishdryingrack.c,
    geb_actionassembledryingrack.c, geb_craftdryingrack.c). Long sticks don't
    stack in 1.30 (varStackMax 1), so 7 from one stack was never craftable.
    [Superseded 2026-10-29 by case 180: the kit is placed and the site takes
    the sticks.] Craft the kit from one long stick and a rope: it drops on the ground. Drag
    long sticks onto its Long Stick slot one at a time: it takes six, stacked
    in the slot; not while the kit is held or in a bag. With sticks in, the kit
    can't be picked up or put in cargo; take them out and it can. With all six,
    look at it empty-handed: "Assemble drying rack" (vanilla's empty-handed
    interact loop, as picking a bush by hand: the building animation needs a
    tool and froze the player with the circle never finishing in the first
    build; vanilla's empty-handed building time) leaves the rack where the kit lay,
    turned its way, and the kit and sticks are gone; fewer than six, no prompt.
    Name, description and prompt in every language; the slot's stick icon.
    The kit only gets its types.xml row (45-day lifetime) once
    gebsfish-types.xml is written again.
159. (2026-10-14) A boat launched after a tow stays where it was launched, for
    every player (geb_boattrailer.c: GebResyncBoat moves the carried boat with
    SetPosition at each 0.2 s sync, at release and 1 s after; GebClearGround
    lifts it clear of rising ground). In the 23:07 test the server had the boat
    at the launch spot while the player's game drew it ~350 m back along the
    road, where its last update had left it. Winch a jon boat on, tow it a few
    hundred meters at speed (80+ km/h), unhitch and launch on land, then again
    into water: the boat stays by the trailer for you and a second player. The
    TEMPORARY "after launch server/client" lines should give the same position.
158. (2026-10-14) Jon boat damage looks, battery and refueling (config.cpp,
    geb_jonboat.p3d, geb_jonboat.c). COT health at 60%, 40% and 0% on each color:
    hull, motor and tank/battery tray go worn, damaged, ruined; white motors stay
    white. Shoot a float and the motor: those zones show it. Attach a car battery:
    it stands visibly in the low tray (still invisible in the 23:07 test, so since
    then it hangs on the boat's own proxy, data/proxy/gebboatbattery.p3d with
    Proxygebboatbattery in CfgNonAIVehicles, like the deck slots, instead of
    vanilla's car-battery proxy), the red clamp on its + post and the black on
    its - post at the stern side (if the posts show by the fuel tank instead, the
    clamps need mirroring); the switch panel's wires look attached; attach,
    "Switch lights" at the box and the
    lights still work. Refuel with a gasoline can from either side while wading,
    from the shore and from inside the boat; not from about 3 m away.
157. (2026-10-14) Fish tank effects in the right places (geb_fishtank.c: attached
    in the tank's own frame instead of with world rotation). Place the tank
    facing each of the four ways: the air stone's, the volcano's and the chest's
    bubbles rise from those three, and the filter's stream and splash fall into the
    tank from its spout, never outside the glass.
156. (2026-10-14) Gebsfish clothes can be worn again (data/clothes/config.cpp:
    full inventorySlot lists instead of "+="). Put on a fishing hat, shirt,
    raincoat, vest, wellies and gloves, in a color and a camo: each goes in
    its body slot. Then hang each on the Fishing Locker: its spot still takes it.
155. (2026-10-14) Condensed canned fish and containers (geb_cannedfish.c,
    containers.c). Open one can of each vanilla kind (a flat tin, a round can
    with a tool, the pate, spread, pork-can and lunchmeat ones): each turns
    into its own opened can, not vanilla's. A worm container won't go into
    a worm container, a cooler into any cooler, a net into a net; bait still
    goes into the tackle boxes, food into coolers, and nothing else does.
    An old tackle box of any color takes the large box's list (pliers,
    hunting knife).
154. (2026-10-14) Sharks' inventory pictures (geb_Shark_Base now the script
    parent of the four sharks, so its GetViewIndex runs). A great white,
    hammerhead, leopard and angel shark in hands, in a cooler and on the
    ground: in inventory they show the old side-on picture, on the ground
    they lie belly-down; still carried two-handed.
153. (2026-10-14) Trailer review fixes. (a) Hitch the trailer, push it a
    little, drive off: it rolls freely (the push used to leave its brakes
    on until unhitched). (b) Winch a boat on, unhitch, push the parked
    trailer a few meters, restart: the boat is still on it (the server used
    to leave its boat where the trailer was parked). (c) Delete the boat on
    a parked trailer: the trailer offers "Winch boat on" again, not
    "Launch boat". (d) Jon boat with its lights on, restart: it's lit for
    everyone at once. Also: the server RPT has no "Net catch 'Shrimp'"
    warning, and with DebugLogs 0 it still shows "Version ... loaded
    successfully!" and any merge notes.
152. (2026-10-14) No Gebs log at DebugLogs 0 (GebsfishLogger.LoggingOn).
    With DebugLogs 0, delete the server's and the client's Gebs/logs
    folders, start the server and join: neither folder comes back, and
    warnings or errors still show in the RPT. Set 1 and restart: the server
    log opens with the banner and the startup lines ("Initializing gebsfish
    config." included), and the client starts its own log once the
    server's config arrives ("Client received config data").
151. (2026-10-14) Rubber boat lights-key spam (modded BoatScript.GetActions
    in geb_actionswitchboatlights.c). Sit in a vanilla rubber boat for a
    few seconds, get out, walk around: the client script log has no
    "NULL pointer ... possibleActions" (ToggleVehicleLightsActionInput)
    lines. Then sit in a jon boat and a car and press the lights key: both
    still switch their lights.
150. (2026-10-14) Trailer rubber band (GebSnapToBall). Tow at 30, 60
    and 90 km/h and in turns, as the driver and as a second player watching:
    the trailer's coupler stays on the car's hitch at every speed instead of
    hanging behind and catching up when the car slows. The client tow log
    line shows "client snap N m" (how far behind it was before the snap, about
    speed x lag). If that number is large but the trailer still hangs back
    on screen, the engine moves the copy again after the post-update queue:
    say so. Also check: no shudder or jolt on the driver's car, the trailer
    doesn't sink or float on the client, a boat on it rides along, and a
    hitched trailer far away (over 6 m off on screen) isn't yanked.
149. (2026-10-13) Boat trailer, stage 3 (never compiled or run here).
    Restart: hitch a trailer (with and without a boat on it), restart the
    server: about 2.5 s after start it is hitched to the same car again, jack
    up, and tows; move the car away first (or delete it) and restart: the
    trailer is parked where it stood, jack down. Tow list: general.json gets
    BoatTrailerSettings.TowVehicles with the six vanilla families; remove
    Hatchback_02, restart, rejoin: the Gunter gets no "Hitch trailer" (and an
    already-hitched Gunter isn't re-hitched after a restart); set [] and a
    modded car hitches. The config editor shows a Boat trailer card that
    edits the list. Rubber boat (each color): winch it on and off as the jon
    boat; it sits on the bunks with its keel just over the keel roller, side
    tubes over the fenders, bow tube at the bow roller, its motor clear of
    the light bar; it launches and floats. Its motor doesn't tilt.
148. (2026-10-13) Jon boat motors (tools/jonboat_motor): in Buldozer and in
    game, by day and at dusk, look at both motors up close: glossy paint with
    soft highlights, duller chips and matte rust, no crackle over the paint,
    flat stickers, darker crevices (the new _as map). The black cowling
    reflects the lake environment map only at grazing angles: if it turns
    mirror-like or foil-like (env maps read stronger in engine than in a
    render), lower the paint shine in build.py (PAINT) or drop Stage7. Check
    worn, damaged and ruined looks.
147. (2026-10-13) Jon boat motor tilt (Model.cfg EngineFolding, TrailerTilt
    and the tiller's two counter-turns, on the new sideways axis_folding pin
    at y 0.62, z 2.55). Winch a jon boat onto the trailer: the motor swings
    up 25 deg over ~2 s, the lower unit up and aft, the cowling forward over
    the stern without going into the fuel tank or battery box, the tiller
    staying level (if the tiller swings down through the deck instead, the
    binarizer gave its vertices to the motor bone, not the tiller: say so).
    Launch: it tilts back down. Steer on the water: steering still turns the
    motor as before. Drive onto a beach and into shallows: does vanilla's
    own tilt lift it (up to 30 deg)? On the trailer the two can add up: if
    the motor ever goes past ~30 deg and into the tank, say so and one of
    them goes. The fuel line still doesn't follow the motor.
146. (2026-10-13) Boat trailer lights and weight (never run here). Tow it
    at night with the headlights on: both tail lenses glow red; brake: they
    glow brighter, for the driver and a watcher; headlights off: dark;
    unhitched: dark; a damaged trailer glows a little less, a ruined one not
    at all. Weight: from a standstill the car pulls away noticeably slower
    with the trailer and slower again with a boat on it, brakes longer, and
    nothing rocks or surges (the push is capped at 60% of the car's mass; if
    it shudders, lower GEB_PULL_MAX). A watcher sees the same, and a car
    with nobody in it rolling on a slope is held back too. Sounds (vanilla
    sets): a clunk on hitching and unhitching (wheel attach/remove), a metal
    crash when it breaks loose, ratchet clicks while winching (combination
    lock dial, every 0.25 s; too quiet or too fast?), a thud as the boat
    settles; nothing plays when a hitched trailer streams in.
145. (2026-10-13) Boat trailer, stage 2, the jon boat on it (never compiled
    or run here). Float a jon boat (any color, with deck gear, battery and
    fuel) with its bow within ~8 m of the parked trailer's bow roller (so
    just behind the trailer is enough), facing within ~60 deg of the trailer's
    way, nobody in it, still: "Winch boat on" shows only standing within ~4 m
    of the roller (widened from 3.5 m / 40 deg / 2.5 m on 2026-10-13: Cole
    got no prompt). It slides onto the bunks in a few
    seconds, smoothly for you and a second player: bottom on the carpet, bow
    at the roller, motor past the rear. Nobody can get in or push it. Hitch
    and tow, back up, break it loose: the boat stays on the bunks for the
    driver and a watcher (no sliding or lag), and doesn't shove cars or
    players. Back the trailer into the water and "Launch boat": it slides
    back ~5.4 m and floats, drivable, gear, fuel and battery as before. On
    dry ground it settles behind the trailer without damage. Restart with a
    boat on a parked trailer: back on it within a few seconds. Delete the
    trailer with a boat on: the boat drops and is a normal boat again. Delete
    the boat on it: the trailer takes another. The boat's own physics after
    launching (float, drive, beach) are as before it was loaded.
144. (2026-10-13) Boat trailer, stage 1 (new; its script was never compiled
    here, so watch the server and client script logs first): spawn
    geb_BoatTrailer. Within a second it has two Gunter 2 wheels, at the hubs
    with the hubcaps out, and it stands level on them and its jack. With
    each vanilla car (Gunter, Olga, Sarka, Ada, M1025, the M3S truck): back
    it up to the coupler; "Hitch trailer" shows standing within ~3.5 m of the
    coupler, looking at the trailer or at the car (since 2026-10-13 the car
    offers it too), only once the car's hitch point (0.2-0.3 m behind its
    bumper) is within ~2.5 m of the coupler, the car stopped and pointing
    within ~65 deg of the line the trailer will swing onto; "Unhitch trailer"
    likewise from either. The M3S cargo truck (no rear damage zone, no engine
    point) must get its hitch at the back, not the front. TEMPORARY: while no prompt shows,
    geb_boattrailer.c/geb_actiontrailerhitch.c log "[gebsfish trailer check]"
    lines to the client script log (what the hitch and winch prompts see);
    read them, then remove the block and the three marked calls. (Removed
    2026-12-15 with the trailer's other debug logs; auto-hitch and seat unhitch kept.)
    First hitch test (18:42): it hitched but never moved and the car hit it like
    a wall: no frame events reach an item, and an item at rest has only static
    collision (fixed: hitched it gets a kinematic body on the small-item layer).
    Check that, and that a parked trailer still blocks. Second test (19:36): no hitch at all; every lined-up
    car sat at the trailer's z -4 (the p3d's tongue is +4.2): the game's model
    space looks like the p3d turned 180 deg. The script measures it from the
    "coupler" memory point (log lines start "turn -1" if so) and converts its
    numbers. Check: hitch at the tongue, the trailer follows with the tongue
    forward, a jon boat winches on bow-first to the roller and launches off the
    back. Third test (20:28): "turn -1" confirmed and hitch/unhitch work, but
    the trailer never followed: making it ACTIVE didn't bring frame events
    either (the car drove 7.5 m off; it neither moved nor broke loose). It now
    ticks from the game's post-update queue (both machines, after the cars
    move). The winch refused a jon boat lying 70 deg off the trailer's line:
    any boat not pointing away (within 100 deg) now winches on.
    REBUILT the same night (Cole: "something like dJointCreateBallSocket",
    after LM's semi trailer, which couples two physics vehicles): the trailer
    is now a CarScript with no engine or seats, rolling freely on its wheels
    (Rear axle, no brakes) and parked on a jack caster (Front axle: two 5 cm
    hubs with no wheel at the jack foot, 4 cm above level ground, braked by
    the always-on driverless brake). Hitching sets it down with the coupler on
    the ball and joins them with PhysicsJoint.CreateBallSocket on the server
    (collisions between the two off); unhitching destroys the joint. Old
    trailers saved as items won't load: spawn a new one. Check: it spawns and
    gets its wheels, parks level-ish on its wheels and jack caster without
    rolling away, wheels turn and spring as it moves, push it by hand ("Push"),
    hitch (it jumps onto the ball once), it follows tongue-first, corners and
    backs up, bounces over bumps, never hits the car, stays hitched through
    hard braking, breaks loose on a jackknife past 80 deg or a crash, the jack
    caster doesn't drag while towing (ball 0.50 m up), the car isn't held
    back or rubber-banded by the joint (it lives on the server only; if the
    driver gets yanked or the trailer stutters, say so), and a jon boat
    winched on rides on it without shoving it. First boot (23:17) crashed the
    server creating the type: the jack caster's wheels had inventorySlot ""
    ("wheel inventory slot '' doesn't exist", then a null read); every vehicle
    wheel needs a real CfgSlots slot, so they got GebTrailerJack_L/R (no item
    fits, not in attachments). Second boot (23:35): the boat winched on
    perfectly, but the trailer never followed the car (client: hitched, ball
    1 m off and then 18 m off, no break-off) and the boat wouldn't launch.
    The joint was server-only; vanilla's car push applies its force on both
    machines (a client simulates its copy of a driverless car), so now every
    machine joins its own copies (GebJoin; brakes-without-driver off while
    hitched, as vanilla's push). Launch/hitch prompts also work looking at the
    carried boat (GebCarrierOf; the game only offers the looked-at object's
    actions, so boats register "Launch boat" too, modded BoatScript.SetActions). TEMPORARY "[gebsfish trailer check] tow
    server/client" lines once a second while hitched (joint, coupler to ball,
    speeds, position): read both logs (removed 2026-12-15). Cole saw the trailer "in the ground a
    little": not explained yet. Six old item-saved trailers load corrupted:
    delete them. Third boot (00:52, 2026-10-14): it follows the car and the
    boat launches and winches back on, but it dragged, the wheels may not have
    turned, and it sat ~1 m in the ground. Both logs: "coupler to ball 1.2 m"
    all along = the two bodies' center-of-mass offsets (joint points are in
    each body's center-of-mass frame): now ball/coupler less
    dBodyGetCenterOfMass. The wheels were on the driven axle (DRIVE_RWD,
    geared to an engine that never runs): the drive moved to the jack caster
    (DRIVE_FWD). The tow log now also prints the gap in car space and both
    centers of mass: the gap should read about 0.
    Fourth boot (01:41): gap 0 (the center-of-mass fix works), but parked it sat
    low with its tires sunk, towed by the Gunter it lifted the car's rear
    wheels, and behind the M3S its nose was on the ground with its wheels in
    the air: the jack-caster hubs near the tongue levered it about. The Front
    axle is now two dummy hubs up on the tongue (never reach the ground) and
    the parked trailer stands on a jack-foot collision box. A TEMPORARY wheel
    line (looking at the trailer and while towing, both logs): wheel count,
    present, each wheel's item, hub position, contact, locked, spin, and the
    axle's height over the ground (0.30 on tires, 0.14 on bare hubs).
    Fifth boot (02:01): "wheels 4 (present 0)", every wheel at 0 0 0 with no
    contact, axle 0.08 m over the ground: the engine never set up the trailer's
    wheel simulation at all (not even the bare dummy hubs). Engine decompile: a
    tire is linked to its wheel only in Car's attach handler, via the type's
    slot table. Two differences from every working vehicle fixed in the model:
    a real driver place (view-geometry seat_driver box, vanilla crew_driver
    proxy on selection crewdriver in view+fire geometry, pos_driver points: the
    engine had rejected ours, "Action selection 'seat_driver' was not found")
    and per-wheel axis memory pairs (wheel_X_Y_axis, which the wheel
    animations now turn about). Check the wheel line again: present 2, hub
    positions at x +-0.88, contact true, axle ~0.30 m over the ground.
    Sixth boot (10:05): still present 0, all at 0 0 0; the Sarka's rear jacked
    up so it could barely move. Cause of the jacking: the client's own joint
    tied the driver's car to its copy of the trailer, which a client doesn't
    simulate ("body active false"): the joint is server-only again (clients
    see the trailer move through the network, as the 00:52+ logs showed).
    The engine now found the seat box but logged "Proxy with bone name
    'crewDriver' was not found": Model.cfg skeleton got a crewdriver bone.
    TEMPORARY wheel probe (server log, "wheel probe 0"): 3-4 s after spawn
    or load it logs the wheels.
    Root cause of "present 0", found in the engine decompile (CarType's fire-
    geometry load): the engine finds each wheel by its inventory slot among the
    proxies of the model's FIRE GEOMETRY, and takes from that proxy the wheel's
    place and its tire link. Vanilla's cars have every wheel proxy there (and
    in the view geometry); ours had them only in the visual LODs, so no wheel
    had a place or a tire and the trailer slid on its hub cylinders (sunk,
    dragging, tires still). The view and fire geometry now carry the two wheel
    proxies and two new hidden ones for the dummy Front hubs
    (data/proxy/gebtrailerjack_l/r.p3d, slots GebTrailerJack_L/R). The
    engine's "not found in FireGeometry" message is never printed in a retail
    RPT, which is why the logs never showed it.
    Also from the 10:05 RPT: 1.8 million (01:41) and 1.0 million (02:01) script
    exceptions, "Could not find zone Engine" from CarScript.OnUpdate: vanilla
    damages a car's engine once its engine point is under water, and the
    trailer backed into the water has none. The trailer's OnUpdate is now its
    own (empty). Next boot: "wheel probe 0" and the tow line should read
    "present 2", hubs at x +-0.88, contact true, axle ~0.30 m; the tires spin
    when towed; the RPT has no "zone Engine" lines; no crewDriver error.
    With real wheels it could roll off a parked spot, so the tires now have a
    parking brake (vanilla's driverless brake, rear maxBrakeTorque 400): parked
    on a ramp it stays put, pushing it by hand rolls it (vanilla's push lets
    the brake off), hitched it rolls freely (the hitch lets it off too).
    Seventh boot (11:00): "present 2", contact true, the tires spin. But the
    ball sat at the bottom of the car and the Gunter's rear wheels hung in the
    air: the ball's ground came from WheelGetPositionLS, which is in the car's
    center-of-mass frame (0.64 m up on the Gunter), not its model space, so the
    ball was ~0.6 m low and the trailer's nose (its jack foot) levered the car
    up. The ground is now where the car's tires touch it. The tow line prints
    "ball height in car space" (about 0.5 on the Gunter) and "car wheels on
    the ground" (should stay 4 of 4 while towing).
    Since 2026-10-13 hitching is zone to zone: any part of the car's back end
    (its bumper's full width) within ~2 m of any part of the trailer's front
    (tongue, A-frame arms, cross-member); the trailer then swings onto the
    ball in the middle. Also TEMPORARY (Cole asked): backing in that close
    of a parked trailer's coupler (under ~4 m/s, lined up) hitches it by itself
    (GebAutoHitchScan, 4x a second, server); "Unhitch trailer" also shows in
    the driver seat while towing and stopped (GebActionUnhitchTrailerSeat). After
    letting go, that car must drive ~3.5 m off before it can auto-hitch again
    (the prompt uses the same 2 m). First log (16:52): Cole had backed the
    Sarka onto the trailer's bed, 4.5 m from the tongue tip, lined up within
    10 deg.
    Remove both (and the PlayerBase/ActionConstructor lines) once the normal
    prompts work. Hitch: the
    coupler sits on a point just behind the bumper about 45 cm up, the jack
    winds up (~1 s). Drive: the trailer follows smoothly for the driver and
    for a second player watching (no jitter, no lag behind the car), the
    wheels turn the right way, it pitches over hills and rolls on side
    slopes, on roads and bridges; full-lock forward turns don't break it off.
    Back up: it swings out like a real trailer; past ~80 deg it breaks loose
    onto its raised jack. Crash into a tree at speed, roll the car, wreck
    it, delete it: each time it breaks loose. Unhitch stopped: jack down,
    parked. Wheels come off only unhitched. Restart mid-tow: back parked
    where it was, jack down. No collision with the car while hitched; it
    blocks again once parked; it can't be picked up. gebsfish-types.xml lists
    geb_BoatTrailer with lifetime 3888000; check the economy keeps it.
143. (2026-10-13) Jon boat tank, battery, lights: put a charged car battery in
    the box (both ways: drag it onto the boat's Battery slot in the vicinity
    inventory, and hold it looking at the box for "Attach", added after Cole
    couldn't put one on; it went in on the next test). Switch the lights off
    at the battery box after getting out: they go out for you and for a
    second player (they used to stay lit until the battery was removed; the
    boat now syncs its own copy of the light switch); in the driver seat press L (does the key reach boats?) and use
    the seat's "Switch lights" prompt (scroll past get out); the hand move
    (DriverShiftGear) finishes, no freeze. Standing by the box, its prompt
    works within ~1.6 m. Refuel with a canister aimed at the red tank within
    ~1.5 m of the cap; the motor top no longer offers it. At night: flood bar
    (brightness 16, 45 m, 110 deg), nav and stern lights, lens glow, deck
    strips; battery visible in the box. Lights on with the motor off drain a
    full battery in ~80 min, the running motor recharges it, removing it
    turns the lights off. Walk into the tank and box (blocked), get in/out of
    the seat, the 0.58 m stern pole doesn't clip the camera, and the boat
    floats as before. The fuel line doesn't follow the motor at full lock.
    The lens glow switches on and off with the lights (geb_lights section in
    Model.cfg).
142. (2026-10-13) Floating catches and the barracuda's inventory picture: drop
    the severum, a pike, the blue marlin, mahi-mahi, angelfish, hairtail,
    alligator gar, lobster and snow crab legs; each lies on the ground with no
    gap. Their inventory pictures should look as before (the crab legs and
    jellyfish may be slightly larger). The great barracuda's inventory box was
    narrowed to halfway between a tight fit and Cole's enlarged box to zoom in
    (Cole said it looked too far away): check it, and whether the ground fix
    itself changed any picture's zoom. Originals of all 22 are in scratchpad
    float_backup / barracuda_before_zoom.p3d. The king and snow crab now
    show upright, claws up (invViewCameraRoll 60 -> 0); if they show upside
    down instead, use 180.
141. (2026-10-13) Fish tank, the rest: the severum swims a 6 s small loop then
    a 6 s lap; the six minnows move as a group near the surface; the five
    plants sway. The treasure chest lid opens over 3 s, gushes bubbles while
    open and closes every 12 s (lid phase is set on each client; if it
    doesn't move, set it on the server instead). The filter's water sheet and
    its small splash run with the bubbles; the filter trickle and bubble hum
    are quiet and only heard within ~4 m (volumes 0.16 / 0.30 to tune); all
    effects and sounds stop when the tank is picked up. Backdrop, diver and
    the thermometer read through the front glass look right. The bubble
    streams fade out just under the surface with no bubbling on top: the
    filter's splash is the only thing touching the water surface.
140. (2026-10-13) Fish tank stand and tank upgrades: place geb_FishTankStand,
    attach the tank from hands. FIRST: do the fish, snail and crab still move
    with the tank on the stand? (If attached items don't animate, the
    fallback is snapping the tank onto the stand top as a free object.)
    Both bubble streams (air stone and volcano crater) start at the right
    spots on the stand and on the floor, and stop when it is picked up. At
    night the hood strip glows and the light (geb_FishTankLight, brightness
    1.1, radius 1.4 m: tune) lights the tank; off when picked up. Snail
    climbs 12.5 cm in 75 s, crab shuffles 2.5 cm (flip offsets if reversed).
    Stand: hologram, 10x5 cupboard, can't be picked up while holding
    anything; neither item is in world loot or any recipe.
139. (2026-10-13) Fish tank (new): spawn geb_FishTank and place it. FIRST:
    do the four fish swim their loops on the placed tank (22 Model.cfg
    animations on source "time", no script)? If they stand still, switch
    them to one user source driven from the clock modulo 6 s in
    geb_fishtank.c; if one swims tail-first, flip its orbit angle1 sign.
    Then: bubbles rise from the air stone and stop when it is picked up;
    the hologram ghosts only the frame and decor; plants never draw over
    the glass; wear looks at 50% and 0%; it sits on the floor; inventory
    picture. It must not appear in world loot (nominal 0) or any recipe.
138. (2026-10-13) Fish drying rack (new): build it from its kit (case 160;
    the kit is refused with CraftDryingRack 0). Once built it stays put: no
    "Pick up", and it can't be dragged into hands or any inventory (Cole,
    2026-10-14; it was carried and placed with a hologram before the kit).
    Hang vanilla carp, mackerel,
    steelhead, walleye pollock and catfish fillets and mod fillets: each hangs
    by its tail on its loop, flesh out (if one shows upside down, flip that
    model's turn sign in GebHangPose). With MinutesToDry 1 they turn dried;
    rain or snow above StallThreshold stops it, wind speeds it up; decay is
    paused only while drying. Restart: progress and poses kept. Refused:
    rotten fillets and lobster/crab parts.
    Check its damaged looks, that it sits on the ground, and its inventory picture.
137. (2026-10-13) Fly, spincast, baitcast and heavy surf rods (new): rebuild
    the PBO with the four rods in data/tools (p3d, _co/_normals/_smdi, three
    rvmats each, their Model.cfg classes and geb_telescopicrod_skeleton), then
    spawn each. In hands the hand sits where it holds vanilla's rod: the fly,
    spincast (underspin) and surf reels hang under it, the baitcaster rides on
    top with the trigger under the index finger. Cast: the five sections slide
    out together, the thick ones stopping first, to about 1.4 m (surf rod
    about 2.6 m), and back in when fishing ends, guides in line. Winding: the
    left hand should be on the fly, spincast and surf reels' handles (each sits
    on vanilla's handle circle, the fly reel's within about 1 cm); on the
    baitcast rod it winds below the reel, which sits on top. Check the
    inventory picture, the dropped rod lying on its side, worn/damaged/ruined
    looks, the repair kit, the back and shoulder slots, and that
    gebsfish-types.xml lists 18 rods, each at nominal 1.
136. (2026-10-12) Fish foods on vanilla packaging (new): spawn each of the 14.
    The pate tins and 250 g cans show their print closed and their own food
    opened (not vanilla pate, pork or lunchmeat), and open by hand into their
    own _Opened class; an opened 250 g can's rim and ring pull stay metal (the
    food color only on the food), and no picture on a 250 g label covers its
    bar code. The three jars show their label, lid color and contents through
    the glass, which stays see-through; Fish Jerky shows no pretzel sticks; the
    snack bags and the box show their print. Each eats like its vanilla item.
    gebsfish-types.xml on Chernarus has short rows for Pajka, Pate,
    BrisketSpread (12/9), PorkCan (5), Lunchmeat (7), Honey (4), Crackers,
    Chips, SaltySticks and BoxCerealCrunchin (12), and the new items copied
    from those rows.
135. (2026-10-12) Canned fish (new): rebuild the PBO with data/food in it
    (config, Model.cfg, fishtin_open.p3d, 15 x _co/_normals, 45 rvmats,
    roundcan_smdi), then spawn each of the 15 cans. Each shows its own label
    in hands and on the ground and holds like vanilla's tuna or sardine can. A
    flat tin opens by hand into its _Opened class (the mod's own model, lid
    rolled back at the far end) and shows its own food, not tuna; it lies
    flat on the ground, the inventory view shows the whole tin, and it falls
    and throws like vanilla's opened tuna; a round can opens with a knife, a can
    opener or a screwdriver into its own _Opened class, its food showing.
    Eat each to the end: the food values are the vanilla can's. Damage one of
    each shape to worn and ruined: the wear shows closed and opened. In
    Buldozer, the opened flat tin's food lights evenly (no tuna bumps) and the
    round can's food shows no sardine-shaped ridges. Server: start on
    Chernarus with DebugLogs 1: gebsfish-types.xml holds a short TunaCan and
    SardinesCan row (nominal 3/min 2 and 3/2), the eight flat tins and seven
    round cans copied from vanilla's rows (Town/Office, Tier1/Tier2, shelves)
    with their _Opened rows, and the log says TunaCan and 8 cans share
    nominal 20 (20 in all); registered in cfgeconomycore.xml, the economy
    keeps about 20 fish tins of each shape on the map after a few hours.
134. (2026-10-12) Squid (new): seven species, four juveniles, squid meat. At
    sea at night with a rod (and juveniles in fish traps), or /give each class.
    Every whole squid and juvenile, dropped on a road, grass and a floor, lies
    flat on its belly or back with its fins spread (none on its side or
    standing on a fin); if one always lies on its side, its rotationFlags
    (17) needs the X bits instead. In the inventory each sits level with its
    arms one way like the bonito, framed like the other fish; the meat sits
    like vanilla's carp fillet. In hands: the Humboldt two-handed like the
    barracuda, the others one-handed like a carp, juveniles in the palm like
    the minnow. Up close at 1, 10, 30 and 80 m: wet sheen, the photo's eye,
    no seams along the back or belly; the Japanese has no white glare streak
    on its back. Rotten shows mold. Clean each adult: 1 to 6 squid meat (the
    Humboldt most), each tube in its species' skin with white flesh inside,
    and it bakes, boils, dries and burns to the shared cooked looks. A juvenile
    has no clean option, can be eaten raw or cooked (all five looks), goes on
    a hook as bait (it gets eaten on a bite) and in a trap, and keeps fresh in
    the Bait Bucket and a water barrel; tackle boxes take it. Each species
    hangs on its mount (small; Humboldt, European and neon on the medium)
    back out, arms to the right. bait.json on a 3.3.2 server gains the four
    juvenile rows; fish.json gains the eleven species rows.
133. (2026-10-12) Net and angelfish: drop the bamboo fishing net on flat
    ground, on a slope and on a floor: it rests on top, no part of the hoop
    below the surface (its loot-box points now match the model). Open the
    inventory with an angelfish next to a severum and a blue tang: the
    angelfish sits level like them (its invViewCameraRoll is 190; if it now
    tilts the other way try about 197, if worse 220).
132. (2026-10-12, reduced 2026-10-14) Fishing effects. The splashes by fish
    weight, the bubbles before a bite and on treasure, and the spear and net
    splashes were taken out (Cole: "more confusing"): every bite shows
    vanilla's own small splash, nothing else at the cast point, and the script
    log has no "Particle file not found". Filleting leaves blood drops at your
    feet for a minute. A rotten fish or fillet dropped on the ground gets
    flies, which stop when it is picked up. A cooler is chilly at all times: on
    the ground, a boat's deck or the locker, empty or full, it puffs vanilla's
    heavy breath vapor just above its highest point every 4 s, whichever way it
    lies; not while ruined or carried by a player. The TEMPORARY "[gebsfish
    cooler check]" lines in the client log gave each cooler's state when it
    changed (removed 2026-12-15; the earlier versions, waiting for frozen or
    0 C food, were never seen in game). The bigger cooler still sits flat on the jon boat's
    deck slots and the Fishing Locker's shelf, about 1 cm clear of the bait slot.
131. (2026-10-11) DayZ 1.30 (bzed's version-130 notes): boot on 1.30 (on
    Experimental, CF-Test instead of CF until 1.30 stable) and read
    script_*.log: no (E) from gebsfish, and no "obsolete" warning for
    OnCEUpdate or CCTWaterSurfaceEx. A loose worm dies in about 90 minutes but
    lives on in a Worm Container, and fish in a cooler go cold, then freeze.
    The spear stabs in a pond and the sea, from the bank and wading, up to 1 m
    deep, and offers nothing on a well or pump. Logs (FindFile with -1): copy
    a gebsfish log in Gebs/logs twice, give both a date prefix four days back
    and add only one name to sessions.txt; after a restart both are gone and
    sessions.txt lists only the current logs.
130. (2026-10-09) Crabs and mounts (D1, E2): hold a king crab
    and a snow crab: both use the one-handed carp hold like a lobster (walk,
    run, crouch, prone, first and third person; the snow crab model lies flat,
    so check it sits right), and the crab legs the mackerel-fillet hold.
    Craft each fish mount with room in a backpack: the small one lands in the
    backpack; with a full inventory it drops beside you, never into a cooler,
    Bait Bucket or tackle box.
129. (2026-10-09) Config sections (#26): back up Documents/DayZServer/Gebs.
    In general.json delete the WeatherSettings and TreasureSettings blocks, set
    "PredatorSettings": null, delete CraftFishMount from RecipeToggles, delete
    only Catches from DigBugsSettings and set DigWormsSettings.Catches to [];
    restart: WeatherSettings and PredatorSettings come back with defaults,
    TreasureSettings as Enable 1, Chance 0.0002, Announce 1, CraftFishMount is
    1, DigBugs has its 4 default rows with its FindChance kept, DigWorms stays
    []. In fish.json delete Species: all 80 rows come back. In junk.json delete
    ContainerJunk and set "Junk": []: the Pot row is back and Junk stays [].
    Cole's own dev general.json holds a TreasureSettings an earlier build saved
    all zero (Enable 0, Chance 0): delete that block once (and
    SpearFishingSettings if it shows Enable 0 with no catches) so they come
    back with their defaults; the mod can't tell them from a deliberate 0.
128. (2026-10-09) Joining from the main menu (#28): with DebugLogs 1, start the
    game fresh, join a server from the menu and fish before dying: it works at
    once, and the client's log shows "Client received config data ... from
    the server." with no "Initializing gebsfish config." after it. Leave to the
    menu and join again (or join another server), and reconnect while the old
    body is still in the world: fishing works at once each time. Offline with a
    customized fish.json, the custom file is used.
127. (2026-10-09) Refused cast (A16): back up the Gebs folder, set every
    fish.json CatchProbability to 0 and junk.json JunkShare to 0, restart and
    cast: no cast, one chat line "Nothing seems to be biting here..." in the
    game's language, and casting again works at once (no 5 s dead rod; the rod
    can be moved or dropped straight away). Holding the button gives one
    line. Restore the backup.
126. (2026-10-09) Old items through the update (A2): on a 3.3.2 server spawn
    the four Fun tackle boxes (one full of lures, a knife and a repair kit, one
    on a jon boat deck) and geb_Bonita fish (in the inventory, in a cooler, on
    a fish mount); stop it, install this build on the same storage and start:
    no create errors for geb_Fun* or geb_Bonita; the boxes load as the Yellow,
    Red, Purple and Green Tackle Box with their contents, on their deck; the
    bonitos show as Pacific Bonito everywhere and fillet into Pacific Bonito
    fillets (one option); a Fun box takes duct tape and epoxy repairs. Old
    bonito fillets are gone (expected). The admin spawn lists don't show the
    aliases; a mission types.xml still naming them logs "will be ignored (Not
    spawnable...)".
125. (2026-10-09) Treasure in a gebsfish container: list geb_RedTackle in
    general.json's TreasureContainers (and nothing else), set the treasure
    Chance to 1 and DebugLogs to 1, and land a few catches: each red tackle
    box holds only tackle-box items, the log names the loot it skipped ("isn't
    allowed in a geb_RedTackle"), and after a restart nothing in the boxes has
    gone. Set the chance back afterwards.
124. (2026-10-09) Custom maps on a dedicated server: on a dedicated server
    running a map gebsfish.c doesn't hook whose world data clears the catch
    list (Sahrani, Artseinen or MelkartV2, as in case 37), with DebugLogs 2,
    the server log shows "<map>Data left the mod's yields out of its catch
    list" after the gameplay settings load, the yield dump that follows lists
    the gebsfish catches first and the map's own after them, rod catches
    include gebsfish species, and a snare catch plays its sound on the client
    with no script error. On Chernarus no such line appears.
123. (2026-10-08) DayZ 1.30 script folders: rebuild the PBO and start a server
    on 1.30 Experimental and one on 1.29 stable: on both, the startup log
    shows the mod's lines (the Gebs config folder and gebsfish-types.xml are
    written), fishing with a rod, the bamboo net, digging bugs and filleting
    a fish all work. In the PBO, $PREFIX$ stays gebsfish and the folders are
    scripts/3_game, 4_world and 5_mission.
122. (2026-10-08) Shared code (D3): on a dedicated server, net in a pond and
    in the sea (each gives its own water's catches), stab with a spear and dig
    for bugs and worms. Hook a minnow, a bullfrog and a salamander: each shows
    its hooked look on the rod and its loose look again when taken off. Fillet
    fish until a hook comes out, catch junk and land a treasure catch: their
    health levels stay inside the configured ranges. Delete
    gebsfish-types.xml and gebsfish-spawnabletypes.xml from
    $profile:Gebs/mpmissions and restart: both come back with the five jon
    boats, gebsfish-events.xml too; the next restart logs
    gebsfish-spawnabletypes.xml as already at this version (gebsfish-types.xml
    is rewritten at every start since the canned fish, case 135). A bait preference typed in lower case in bait.json still
    applies.
121. (2026-10-08) Slot icons (F38): look at a jon boat's attachments: both
    deck spots show a crate. Look at an empty fish mount: its slot shows a
    white fish (a bass side-on). A blank slot there means the mod's imageset
    didn't load: gui/gebsfish.imageset has to be in the PBO, and AddonBuilder
    only copies *.imageset when it is in its "files to copy directly" list.
120. (2026-10-08) Bite timing (A9): on a dedicated server with time
    acceleration, cast just before 05:00 and just before 17:00 (two of the
    hours where the cycle length changes) and let the cast run across the
    hour: every bite the client shows lands, and with DebugLogs=1 the client
    and server log the same "Cast conditions". Runtime case 14 covers the rest.
119. (2026-10-08) Mount placement (C2): with each board, aim at the floor of
    a doorway, across a parked car, into a tent and through a closed door: the
    hologram is red and the server refuses it (a modified client can't push it
    through). Open floor: green, and the board stands on its bottom edge. Hang
    it on a house wall, a log cabin wall, a player-built wall and a rock face:
    green as before, also above head height. Aim at a closed door, a car's
    side, a tent and another mounted board: red. A board on the floor pushed
    back against a wall still places.
118. (2026-10-08) Detail levels and shadows (A24): walk away from the jon
    boat, on land and afloat (5 to 400 m), and from a snow crab, flathead
    mullet, blue tang, jellyfish, lobster, angel shark, chinook, gar, a
    crankbait, the bait bucket and the fish knife lying on the ground (1 to
    80 m): each steps down without holes, spikes, webbing between legs, a lost
    eye or a color jump, and up close each looks as before. On the jon boat
    at every distance the motor turns with the steering and the propeller
    spins with nothing left behind. In sunlight, the snow crab, blue tang,
    alligator gar, angel shark, black devil snail, jellyfish, hairtail, small
    tackle box and bamboo net lying on the ground cast a shadow (they had
    none). Open geb_jonboat.p3d, bamboofishingnet.p3d and one lure in Object
    Builder once.
117. (2026-10-08) Great Barracuda (new): in warm sea water with a rod and a
    spoon or sardine, at dawn, catch one (/give geb_GreatBarracuda works too).
    Check it in hands (two-handed, like the pike, not through the arms),
    lying on the ground on its side, its inventory icon, at 10, 30 and 80 m
    (four detail levels switch without popping), whole, damaged and rotten.
    Up close: the photo's own eye (golden ring, dark pupil), its dark bars
    and silver flanks on both sides, the back dark with the bars crossing it,
    no seam along the back or belly, golden dorsal and anal fins, the dark
    tail running out of the stalk without a white edge. The mouth: slightly open, the fangs ivory, the inside
    dark from every side (no daylight through it); the teeth go only at a
    distance (the two far detail levels have none). Fillet it (2-4 fillets): the fillet
    shows barracuda skin and white meat, and cooks and rots like the others.
    Hang it on a medium mount: head right, upright, inside the field. Open
    greatbarracuda.p3d in Object Builder once.
116. (2026-10-08) Jon boat physics (B9): drive it into a pier, a rock and the
    shore bow first and stern first: the bow and the motor touch them where
    they are drawn (nothing passes into them, no invisible wall beside the
    hull). Afloat it sits level, the waterline a little below the floor's
    edge; beached it rests on its bottom. Stand in it: on the floor and the bow
    deck, not on air beside it. Sit in every seat: the driver on the rear deck
    at the tiller, passenger 1 on the bow deck, 2 and 3 on the middle bench, no
    one inside a bench; the get-in prompt shows looking at each seat. Shoot the
    driver, the sides, the bow, the motor and the propeller: each hit lands
    (driver hurt, the right damage zone loses health). Steer: nothing about
    the motor's collision stays behind when it turns.
115. (2026-10-08) Physics shapes (A13): drop and throw each hard lure, a
    bullfrog, minnow, salamander, crayfish, snail, clam, mussel, starfish,
    jellyfish, lobster claw, the small tackle box, a pike, a bonito, a great
    white and the fish knife onto a road, grass and a floor: each lands and lies
    still on its side on the surface (no falling through, no floating above
    it, no standing on a fin); a lure on a rod and every item in hands sit as
    before.
114. (2026-10-08) Help texts (C12): start a server on Cole's 3.3.2
    general.json (five TreasureSettings ...Info strings blank): the log says
    "general.json: brought N help texts up to date", the file now has the
    current text in those five and every other ...Info, all settings are as
    they were, and the config editor shows the "i" for the five treasure
    fields. Restart: no such line, and the file is byte-identical.
113. (2026-10-08) Predators near a town (A10): with PredatorSpawnChanceFishing
    at 1 and DebugLogs at 2, fish from a pier in a coastal town until several
    wolves or bears have come: every one stands on open ground (none on a roof
    or a bridge), and the log shows "on a building or rock ... Retrying" lines.
112. (2026-10-07) Catches like vanilla food (B8): a whole fish, a crayfish and a
    fillet look the same at every health level, and once rotten they show the
    mold at full health as well as when damaged.
110. (2026-10-06) Lure hooks and lip: the Popper, Yellow Crankbait, Squarebill
    and all four Curly Tail Jigs show light silver hooks like the Purple
    Crankbait's, in hands, on the ground and on a rod, and still look right
    when damaged and ruined; each jig keeps its own color with a silver hook;
    the Squarebill carries the same hook sets as the others, its bill is clear
    blue, its face looks as before and its belly has no hole where the old
    eyelet was; the Yellow Crankbait keeps its own clear lip.
111. (2026-10-06) Config editor (B17, C10, A3): load a fish.json with a null
    Species row, a row without Classname and a geb_Bonita row, and a bait.json
    with a bait row without BaitClassname: every tab draws, the bad rows are
    named with Remove, geb_Bonita is flagged as renamed, the download keeps the
    file as loaded, and the nine fish fields have working "i" buttons.
169. (2026-10-18) Lure inventory pictures and the ground (spinner, popper,
    purplecrank, yellowcrank, squarebill, spoonlure and curlytailjig .p3d:
    loot box fitted, invview from the side, from +X for the two jigs so their
    hook point rides up, invviewcameraroll on the Geometry LOD; geb_Lure
    rotationFlags 12): every lure fills its inventory slot, seen broadside
    and turned diagonally with its head (eye, lip or line tie) up and to the
    right, instead of small and seen from the head end. If one comes out head
    down-left, the roll's sign is the other way round in game: flip the sign
    of every lure's invviewcameraroll. On a rod's hook slot the
    picture matches. Dropped, each lies on its side on the ground, not
    hovering and not standing on its nose.
168. (2026-10-18) Feather Jig (new; tools/featherjig builds data/tackle/
    featherjig.*): rebuild the PBO. Spawn geb_FeatherJig: "Feather Jig" with
    its description in each language. In the inventory it fills its slot
    diagonally, head up and to the right. In hands, on a rod's hook slot and
    on the ground (on its side) the lead head, silver hook with its eye on
    top, thread collar and brown feather skirt look right; the feathers cut
    out cleanly (no gray or white fringe, no holes) and stay visible under
    water, tinted like the head. Walk away: four detail levels swap without
    jumps. Damaged and ruined looks. bait.json has a geb_FeatherJig row (a
    4.0.0 file gains it on 4.0.1's first start); with DebugLogs=1 panfish
    weigh x2.3, trout and salmon x2, small saltwater x1.9. It spawns as loot
    (types.xml 3/1, tools) and in tackle-box cargo, and tackle boxes take it.
167. (2026-10-18) Fish over the water (F1): rebuild the PBO with AddonBuilder, so the
    fish models are binarized again with their materials' AlphaTest32 (a test
    binarize of the cutthroat turned its material flag word from 0 to 0x80). Drop
    each of the 21 (alligator gar, Asian seabass, bluegill, bowfin, brook, lake,
    rainbow and cutthroat trout, humphead wrasse, king crab and its legs,
    largemouth, smallmouth, spotted, striped, white and Neosho bass, yellow perch,
    redbreast sunfish, sockeye salmon, Atlantic sailfish, walleye) into shallow
    water and look from above the surface and from under it: the water tints
    and blurs it like the white grunt, it isn't drawn crisp on top. In the hand
    and on the ground: the fins are whole (the cutthroat's and wrasse's
    see-through fins show as solid fins, not lacy), no white or black rim runs
    along a fin edge, and nothing on the body is see-through. Let one rot: the
    rotten look keeps the same fins.
166. (2026-10-18) Cherry salmon skin: hold a cherry salmon beside a steelhead
    trout and a rainbow trout, in hands, in inventory and on the ground: the
    cherry salmon is olive-backed with black spots and a row of dark oval parr
    marks down a rosy flank, not the steelhead's blue-black back. Look along
    its back and under its belly up close for a seam where the two sides meet,
    and at the tail join for a pale patch. Fillet one: the skin side carries
    the same marks, the flesh is a paler coral than a steelhead fillet's, and
    the fillet still bakes, boils, dries, burns and rots with vanilla's looks.
    Both sides render right on vanilla's fillet model, so this is a look check,
    not a mapping one.
171. (2026-10-18) Red-bellied Piranha (new; tools/piranha builds the model
    and all four textures from the FBX and photo Cole supplied): in warm
    fresh water with a rod, by day, catch one (/give geb_RedBelliedPiranha works too).
    Check it in hands (one-handed, the carp grip, held by the body and not
    through the arm), lying on the ground on its side, its inventory icon,
    and at 10, 30 and 80 m: three detail levels switch without popping and
    the fins stay thin at the far ones. Up close, from the side, from above,
    from below and head on: a dark slate back, silver flanks under brassy
    spangling, the orange-red throat, breast and belly, red at the base of
    the anal fin, a broad dark band across the tail, and no seam along the
    back, the belly or where the head meets the flank. The eye is the
    photograph's own and must not read as painted. The mouth: the lower jaw
    juts, the teeth are ivory against a dark gap. Scales and fin rays should
    catch the light (the relief map is the model's own bake, flipped to the
    mod's green-down convention and leveled to vanilla's strength, so a
    wrong sign would show as lighting that runs backwards along the flank).
    Let one rot: the rotten material swaps in and dulls the sheen. Fillet it
    (1-2 fillets): the fillet shows piranha skin on one side and lean white
    meat on the other, and bakes, boils, dries, burns and rots with vanilla's
    carp looks. Hang it on a small mount: head right, upright, inside the
    field. Put it in a cooler and a fish tank. Check `fish.json` gains its
    row and `bait.json` its pike-and-muskellunge bait preferences on an
    existing 4.0.0 server. Open redbelliedpiranha.p3d in Object Builder once.
172. (2026-10-19) Southern Stingray and Ocellate River Stingray (new;
    tools/stingray builds both models and all their textures from the
    CadNav model Cole supplied and one photograph per species): catch each
    one (/give geb_SouthernStingray, /give geb_OcellateRiverStingray) -
    the southern on a rod in warm sea water at night, the river ray on a
    rod or a large trap in warm fresh water. Check each in hands (the
    southern two-handed like the flounder, the river ray one-handed like a
    bass; neither should pass through the arm), lying on the ground, its
    inventory icon, and at 10, 30 and 80 m: four detail levels switch
    without popping and the tail stays unbroken at the far ones. Up close,
    from above, below, head on and both three-quarters: the back is the
    photograph (the southern's dull olive-brown with its eyes and
    spiracles, the river ray's orange ocelli ringed with black), the belly
    is plain cream with the mouth, nostrils, five pairs of gill slits and
    the cloaca showing, and there must be no seam round the rim where the
    two meet, none where the tail leaves the disc, and no background from
    the photograph (white sheet, caption text, sand) anywhere on the skin.
    The sting should read as a barbed spine lying on top of the tail about
    a third along, not as a painted stripe. Let one rot: the rotten
    material swaps in and dulls the sheen. Fillet each (2-4 and 1-2
    fillets): white skate-wing meat on vanilla's catfish fillet model,
    cooking and rotting with vanilla's catfish looks. Hang
    each on a medium mount: head right, upright, inside the field, the disc
    flat against the board. Put one in a cooler and in the fish tank. Spear
    one in the shallows. Check `fish.json` gains both rows and `bait.json`
    their bait preferences on an existing 4.0.0 server. Open
    southernstingray.p3d in Object Builder once.

170. (2026-10-18) Trout fillet skins: fillet a rainbow, a brook, a brown, a
    cutthroat and a lake trout and a vanilla steelhead, and hold the six
    fillets together, in hands, in inventory and on the ground. They should
    no longer read as one item with six names. The rainbow's skin side is an
    olive back under heavy black spotting with a rose stripe and a silvery
    belly; the brook's has the pale worm-track vermiculations over the back,
    yellow spots, red spots in blue haloes and an orange belly along the cut
    edge; the brown's has big black spots in pale haloes with orange-red
    spots along the flank; the cutthroat's is an olive-gold flank whose black
    spotting crowds towards the tail, over a rose line and a cream belly; the
    lake trout's is dark gray-green under the pale cream spots a lake trout
    is covered in, fading to a white belly; the steelhead's is still its
    blue-black back over pale silver. Hold each fillet beside its own live
    fish: the markings should be the same fish -- same back, same spots, same
    belly. Look along the cut edge at the belly for a seam or a smeared band,
    and at the tail end for the pattern stretching. On the Lake Trout's belly
    a black squiggle the live skin carries -- what is left of a watermark on
    the photograph it was painted from -- is covered with a patch of the same
    skin from further forward -- in two places, the big stroke and two
    smaller fragments of the same ink on the cut edge further back -- so
    look at both for a repeated run of scales.
    Hold the flesh sides together too: the eight fillets on this model each
    have their own flake pattern now (entry 173), and their colors run
    deepest to palest -- cherry salmon, brook, rainbow, cutthroat, brown,
    lake -- with the sockeye's deep red and the chinook's orange-red above
    them. No two should read as the same meat, and the cut edge of each
    should still step down from its face rather than being one flat color.
    Bake, boil, dry, burn and rot one of each: those stages use vanilla's
    steelhead textures as they always have, so only the raw fillet differs.
    The squiggle is still on the live Lake Trout itself, just behind its
    pelvic fin: Cole decided on 2026-10-19 to leave it there, so it is not
    a bug to report.

173. (2026-10-19) Fillet meat pictures: fillet a rainbow, a brook, a brown, a
    cutthroat and a lake trout and a cherry, sockeye and chinook salmon, and
    lay the eight meat sides together in hands, in inventory and on the
    ground. They were one photograph with eight tints on it; each is now its
    own picture as well as its own color, so no two should have a flake in
    the same place. The Chinook's flakes are the broadest with the boldest
    white fat lines, the Cherry Salmon's finer and converging, the Sockeye's
    the darkest red; the Brown and Lake Trout are the pale ones, cream rather
    than salmon pink, finely ribbed, the Lake Trout palest of all. Look along
    the cut edge: the thick rim is the same flesh seen end on and should sit a
    shade darker than the face, not left behind at some other color. Look at
    the thin front spur and the tail end for the pattern stretching or for a
    streak that is not flesh. Check the skin sides are exactly as they were.
    Bake, boil, dry, burn and rot one of each: those stages use vanilla's
    steelhead textures as they always have, so only the raw fillet differs.
    Not checked in game or in Buldozer -- the renders this was judged on were
    made with the mirrored fillet model, which lights normal maps inside out,
    so trust the game over those pictures.

174. (2026-10-26) Reel-in minigame (geb_reelfight.c, geb_reelhud.c): never run in
    game. On a dedicated server with a client (not offline only), cast, wait for
    the bite and release as usual. The character must stay in vanilla's "fish
    biting" loop, and two thin white outlined bars must appear low in the middle
    of the screen (REEL above TENSION, tiny labels, depth/temperature/species
    above them, the hint below fading after about 5 s). Hold the left mouse
    button: tension climbs and reel progress fills, at once (client-side
    prediction) and corrected a few times a second by the server; let go and
    tension falls. A reel click at 25, 50, 75 and 100 percent. Keep holding
    through one of the fish's runs (the tension jumps while you hold): it turns
    yellow near the top of the sweet spot, red and pulsing in the snap zone, the
    line creaks, and after about a second the line snaps: red "LINE SNAPPED!",
    a chat line, the snap sound, the fail animation, the hook or lure AND its
    bait deleted (check the rod's Hook slot and the hook's Bait slot), and the
    rod 16.5 health lower (15 extra plus the usual 1.5). Land a small fish: the
    catch at your feet as before, "LANDED!" with its name and weight, the catch
    animation, predator and treasure rolls in the log as before (DebugLogs 1
    also logs "Fish on" and "Fight over"). Then check: text actually renders
    (script-made TextWidgets use the engine's default font; their size comes
    from SetTextProportion) and the untextured ImageWidgets draw as solid bars;
    1440p looks the same as 1080p; ReelMinigameHudLayout 1 puts the bars at the
    right edge; opening the inventory mid-fight hides the bars; dying or being
    hit mid-fight ends it with no catch and the bars go; ReelMinigameEnable 0
    gives vanilla's instant catch; an old general.json gains
    ReelMinigameSettings on the first start. The server reads the button from
    the client's own INPUT_UDT_REEL message once one has arrived, and from the
    synced input controller (IsUseItemButton) before that; if reeling does
    nothing at all, neither is arriving.
    After the 2026-10-26 review: the result travels as sync juncture 173 (the
    id is one byte on the wire; 27451 arrived as 59 and nothing ever ended)
    with a magic int first, and the server only acts on its own result. Also
    check: let go for 10 s and the fish gets away with the bait, the hook or
    lure kept ("IT GOT AWAY"); open the inventory mid-fight and click around:
    nothing reels, and after 10 s the fish is gone; with
    ReelMinigameEscapeEnable 1 that takes ReelMinigameEscapeTime (6 s); a
    landed fish that vanilla's hook-loss roll takes shows "IT SHOOK THE HOOK!"
    and the hook is gone; quit the game the moment a line snaps (before the
    result reaches you): after reconnecting the hook or lure and bait are gone
    and the rod has taken the damage (settled on the server in OnEnd).
    After the 2026-10-26 tuning and color pass: the tension fill grows with
    the button held, as before, all in the color of the zone it is in (yellow
    below 25 %, green 25-80 %, red above 80 %, pulsing); a thin strip under the
    bar shows the three zones in those colors (it replaced faint tints inside
    the bar, which hid the moving fill in game); the zone word and labels take
    their zone's color. Reel progress must ONLY rise while the tension is in
    the green (holding in the yellow or red adds nothing). Adrenaline (new
    3_game PPERequester_GebReelAdrenaline, registered through a modded
    PPERequesterRegistrations): hold into the red and the screen edges close
    in dark red, throbbing with a heartbeat sound (geb_Heartbeat_SoundSet) that
    speeds up the longer you stay; it fades over about 2 s once you are out. A
    snap jolts the view red and blurs it for about a second and a half. Check
    it stops completely (no leftover vignette or tint) after the fight, on
    death mid-fight, and with ReelMinigameAdrenalineEnable 0 (no effect, no
    heartbeat); with ReelMinigameSoundEnable 0 the effect shows but the
    heart is silent. Make sure it sits fine beside vanilla's own effects
    (hit flash, bleeding, night vision). An existing general.json that already
    has ReelMinigameSettings gains ReelMinigameAdrenalineEnable 1 on the next
    start.
    After the 2026-10-26 restyle (Cole: "too boxy and small"): no white
    outline boxes any more. Both bars are rounded, on a dark see-through
    track: REEL in blue with dark marks at each benchmark, TENSION in its
    zone's color with a white knob in a dark ring riding the fill's end;
    the fish's name sits above as a title with depth and temperature under
    it; everything about a quarter to a third larger (540 px wide at 1080p).
    The round ends are vanilla's circle (set:dayz_gui image:circle, as on the
    inventory's health marks) tinted by SetColor, each inside a frame with
    CLIPCHILDREN that shows one half (GebReelPill). Check: the ends are round
    on both bars and both layouts (square ends = the circle didn't load; a
    darker lens at each end = the clipping didn't work and the halves
    overlap the middle), the fill, its shine, the marks and the knob draw
    over the track (draw order by sort: GebReelSort), the knob follows the
    tension smoothly, and the text is readable at 1080p and 1440p.
    After the 2026-11-17 redesign (Cole: "small text", wants it "clean and
    professional"; picked from tools/reelhud/preview.html, which simulates it):
    no panel, no fish name or depth line, horizontal only. ReelMinigameHudLayout,
    ReelMinigameShowSpecies and ReelMinigameShowDepth are gone (an old
    general.json that still has them must load normally; the keys drop out the
    next time the file is saved), as is the right-edge layout; MetricUnits now
    only switches the landed weight between lb and kg. At 1080p, check:
    REEL (15 px, light gray) with the percentage (22 px, white) on the same
    baseline at the bar's right end; the blue reel bar 560 px long, 10 px high,
    on a dark see-through track with dark notches at 25/50/75 %; TENSION with
    the zone's word (16 px) in its color on the right; the tension bar as
    three separate segments with 3 px gaps, round only at the far left and far
    right, the current zone bright and the other two dim, and a small white
    fish sliding along it: the mod's bass icon (set:gebsfish image:fishmount,
    the fish-mount slot icon), about 58 px long, facing right, with a thin dark
    outline from four dark copies (a white box or nothing = the imageset
    didn't load; check gui/gebsfish.imageset is packed). The tension
    bar's bottom edge sits about 198 px above the screen's bottom, clear of the
    quickbar. In the red the zone segment and SNAP! pulse together. During a
    fish's run the reel label reads FISH IS RUNNING · EASE OFF in orange and
    the reel fill turns orange, back to blue/REEL when the run ends. The hint
    is one centered row under the bars: vanilla's left-mouse-button icon
    (set:dayz_gui image:left_mouse, as on vanilla's own action prompts) with
    a dark copy just under it, "Hold to reel", the icon again, "Release to
    ease off" (the words are measured with TextWidget.GetTextSize:
    overlapping or wildly spaced pieces mean it returned nothing and the
    estimate was used). With a gamepad as the current input the icon is the
    use action's gamepad button instead (InputUtils, as vanilla's console
    prompts). It fades out
    after 5 s. The result title is 58 px with a short colored rule under it
    (green landed, red snapped, white otherwise) and the line under it; it now
    stays 3 s. Text must have no heavy black outline: a soft drop shadow and
    a faint edge only, readable over bright sky and snow. Then at 1440p (same
    layout, everything 4/3 larger) and with ReelMinigameHudScale 0.75 and 1.5.
    Also switch the game to a language with long hint words (German,
    Hungarian) and check the row stays centered.

175. (2026-10-26) Fresh catches (geb_catchlanding.c, geb_freshcatch.c): never
    run in game. On a dedicated server with a client watching and a second
    client standing nearby: land a fish with a rod (minigame on, then off).
    Both clients must see a copy of the fish leave the water at the cast point
    with vanilla's fishing splash (particle and sound), fly in an arc to the
    angler's feet head first, its body swinging like a beating tail, and over
    the last stretch turn to lie exactly as the real fish lies; then the real
    fish shows there with no jump or double. Check the head really leads (the
    model axes come from the fish mounts' poses, GebMountPoses; a fish flying
    tail first or on its back means the axes are off) on a few species
    (bluegill, pike, a shark, a vanilla carp). After the flight the fish must
    flop: small hops and flips (ThrowPhysically, then dBodyApplyImpulse and
    dBodyApplyTorqueImpulse on its physics body), frantic at first, slower and
    weaker, for about 60 s (CatchFlopTime), then still. Watch for: hops too big
    or too small (GebFlop: rise 2.1 m/s small fish to 0.8 m/s big, scaled by
    its own physics mass), fish falling through the ground or sliding into the
    water, big sharks behaving badly, and both clients seeing the same
    movement. Pick it up mid-flop: it stops, and dropping it again does
    nothing. Pick it up during the flight: the copy vanishes and it is in your
    hands. A client that walks up after the flight sees no flight. Offline the
    same must happen. CatchFlightEnable 0: no flight, it flops at once;
    CatchFlopEnable 0: it flies, then lies still. Lobsters, squid and junk
    neither fly nor flop. An existing general.json gains CatchLandingSettings
    on the next start. Only whole fish register the synced state (four
    variables on Edible_Base, in its constructor), so no other food changes.

176. (2026-10-26) Red-bellied Piranha and both stingrays, repaired in place
    (data/fish/redbelliedpiranha.p3d, southernstingray.p3d,
    ocellateriverstingray.p3d): Cole saw the piranha "totally black kinda see
    through" and both rays invisible in the inventory. The piranha's faces
    were wound outward with outward normals (the OBJ's way; MLOD is the other
    way round) and every face UV was 0,0 (UVs only in #UVSet#), which samples
    the texture's black corner; now reversed, normals negated, face UVs =
    UV set 0, as every other fish. The rays' invView sat exactly below the
    box center: the engine's inventory look-at (up +y) only guards a camera
    straight above, so straight below is degenerate; it now leans 2 degrees
    toward +x, roll 180 kept. Check in game: the piranha lit and solid from
    every side, in hands, on the ground and in the inventory; each ray's
    inventory picture shows its back, snout to the right (a software render
    of the engine's camera says so; if it is mirrored or upside down,
    change invviewcameraroll in the Geometry LOD). tools/piranha/build.py and
    tools/stingray/build.py write the fixed form; tools/p3d_sanity.py checks
    every model for all three faults.

177. (2026-10-26) Atlantic blue marlin re-skinned (bluemarlin_co / _normals /
    _smdi.paa; model and UVs unchanged) from IFREMER's CC BY 4.0 photo,
    painted texel by texel onto the model's own UVs and graded to a live
    marlin's blues at Cole's request ("super blue"). Cole rejected two
    repaints of this fish on 2026-10-04, so check it in game before anything
    else is built on it: on the ground (on its side) and in hands, in daylight
    and dusk, from the flank, the back, below and head-on. Look for: the tail
    and fins matching the back (no color line at the tail root), the eye
    (the photo's own), the jaw and bill (photo detail, not flat blue), the
    belly underside (mirrored along its midline, so faint symmetric marks are
    expected), the low ridge along the back behind the dorsal, and the relief
    (mean tilt 0.05; too strong = wrinkly, lower in tools/marlin/maps.py).
    The fillet's skin side (bluemarlin_fillet_co.paa, on vanilla's mackerel
    fillet model) was repainted 2026-10-27 from the same photo and grade
    (tools/marlin/fillet.py); its meat face, cut ends and the flesh-colored
    strips along its edges are unchanged. Check it in hand and on the ground:
    navy back along the top edge, silver flank, no ghost of the pectoral fin
    on the front third (healed out of the photo for the fillet), and the
    vanilla mackerel relief map's glints near the cut end still reading as
    skin, not as stripes.

178. (2026-10-28) "Dismantle drying rack" (geb_actiondismantledryingrack.c,
    geb_FishDryingRack.GebDismantle): Cole chose take-apart over picking the
    rack up whole. Never run in game. With empty hands, look at a built rack:
    the action shows (not with anything in hands), plays vanilla's by-hand
    work loop for about 10 s and finishes. Then: the fillets on it lie on the
    ground under where it stood (dropped in its footprint), the Fish Drying
    Rack Kit lies there turned the rack's way, and six separate long sticks
    lie beside it (one per item, as long sticks don't stack); all in the
    rack's condition. The rack is gone for everyone nearby and stays gone
    after a restart. Place the kit elsewhere, put the six sticks into its
    site and assemble it (case 180). Also: a ruined rack dismantles into ruined parts; a damaged
    one gives damaged ones.
179. (2026-10-28) Fish Net Traps on the bottom (geb_trapbuoy.c,
    geb_actionpulluptrap.c, general.json DeepTrapSettings; buoy model by
    tools/buoy): Cole's idea (a buoy on top, the trap on the sea bed, only in
    5 m of water or more, the player standing on the boat). Never run in game.
    - Standing on the jon boat (and on vanilla's rubber boat), at sea and on a
      deep lake: take a Fish Net Trap in hand, Place, aim at the water beside
      the boat. The hologram should sit level on the water where you aim and
      be vanilla's white ghost (the trap's own _deployable material) where the
      water is 5 m deep or more and nothing is over the spot; the dark ghost
      (_undeployable) over the boat itself or under a pier; where it's
      shallower vanilla's placement takes over as before. Also from a pier
      standing up to about 2.5 m above the water (case 181 for the reach).
    - Place it: vanilla's placing animation, then the trap is on the bottom
      under the spot (check with an admin tool or free camera) and a buoy
      floats on the surface over it, bobbing gently, its red-and-white float
      about a third under water. Only one buoy, also offline.
    - The trap fishes from the bottom: leave (no player within 15 m) and come
      back after 5-20 minutes. "Pull up trap" on the buoy with empty hands
      (not with anything in hands): about 5 s at 5 m, longer deeper. The trap
      lands in the hands, the catch in the inventory (by the feet when full),
      the buoy is gone. Pulled up early: the trap is folded, still holds its
      worms, and can be placed again.
    - Bait: worms go into a carried trap's bait slot now (vanilla allowed it
      only once set on the ground); placed baited, its catch chances follow
      the worms. Shore placement in the shallows is unchanged.
    - Restart with a trap on the bottom: the trap and the buoy both come back
      and the haul still works. A buoy whose trap is deleted goes within two
      minutes. Shooting the buoy does nothing.
    - DeepTrapSettings: Enable 0 brings vanilla's placement back everywhere;
      MinWaterDepth changes the depth needed. Watch the script log for errors
      from the Hologram changes while placing other things (tents, crates,
      fish mounts) too.
180. (2026-10-29) Drying rack kit placed like vanilla's kits (Cole: "create a
    drying rack kit ... design a model for that and then you can actually place
    it, because now its kinda wonky"). geb_fishdryingrack.c (kit, new
    geb_FishDryingRackSite, modded LongWoodenStick), geb_actionassembledryingrack.c,
    new geb_actionpackupdryingracksite.c, data/tools/config.cpp (kit,
    geb_FishDryingRackKitPlacing, site), Model.cfg fishdryingracksite, models
    fishdryingrackkit.p3d / fishdryingracksite.p3d by tools/dryrack/build_kit.py.
    Never run in game.
    - Craft the kit (long stick + rope): it goes into the inventory (the ground
      if full) and looks like four bundled stakes with rope wound round the
      middle, standing in the hands and lying on the ground like vanilla's
      kits; check its inventory icon.
    - In hands, Place: the hologram is the whole rack, upright, white where it
      fits and dark where it doesn't (a slope, a wall, a tent); rotate it. Place
      it: vanilla's kit placing animation and shelter-site sounds, the kit is
      gone, and a "Fish Drying Rack Site" stands there, its four stakes where
      the hologram's legs were, twine round them, the rope coiled at one end.
    - Put long sticks into the site's Long Stick slot one at a time (vicinity
      inventory): a stick lies inside the stakes for each one (1..6, also for
      a stick dropped onto the stack already there), for everyone nearby, and
      after a restart. Take one out: one fewer shows.
    - With six in, "Assemble drying rack" (empty hands): the rack stands exactly
      where the site was, turned the way the hologram was; site and sticks are
      gone. Fewer than six: no prompt.
    - "Pack up drying rack site" (empty hands, about 5 s): the kit comes back
      into the hands, any sticks in the site fall beside the player, the site is
      gone. The site can't be picked up or dragged into an inventory.
    - Dismantle a rack (case 178): the kit and six sticks come back; the kit
      places again.
    - Old kits: a kit saved before this that held sticks drops them (one long
      stick each) where it lies after the restart, and takes no sticks now.
181. (2026-12-07) The 4.0.2 review's fixes (Cole: "fix them all"). Never run
    in game.
    - Placing anything (tent, crate, fish mount, Fish Net Trap) and jumping,
      raising the hands or stepping into water mid-placing: the placing ends
      as in vanilla, with no crash and no script errors (Hologram.UpdateHologram
      in geb_trapbuoy.c no longer touches the hologram vanilla just deleted).
    - Deep trap reach (GebDeepTrap.REACH 2.8 m, feet to the spot on the water):
      from the jon boat the hologram is white nearly 3 m out; from a pier deck
      about 2.5 m up, only a little over a meter out, and dark beyond. Every
      trap placed can be pulled up from where it was placed ("Pull up trap"
      shows on its buoy).
    - Spacing: with a trap on the bottom, the hologram is dark within 4.5 m of
      its buoy; a second trap 5 m away hauls only its own catch.
    - Lifetime: a trap on the bottom and anything lying round it are still
      there after more than 8 hours (an admin tool's lifetime readout should
      follow the buoy's). Pulled up, the trap is back to a trap's own lifetime.
    - Lost buoy: on a server whose types.xml has no geb_TrapBuoy row, set a
      trap on the bottom and restart: a minute after the start a new buoy
      floats over it and the haul works. With the row, no second buoy appears.
    - Fresh catch on a pier or a boat: land a fish standing at the edge; it
      flops on the deck and never off it into the water (on a beach it still
      may end in the shallows). With CatchMethod changed so a king or snow crab
      is a rod catch, it lands without flying or flopping.
    - Reel: a junk Pot (junk.json default) comes in without runs and without
      "FISH IS RUNNING". Disconnect while holding the button mid-fight: the
      line goes slack (an escape after the slack time), not a snap. An
      inventory move made while reeling still goes through.
    - general.json: delete ReelMinigameEnable, ReelMinigameSoundEnable,
      CatchFlopEnable and MinWaterDepth from their sections and start the
      server: each comes back with its default (1, 1, 1, 5). ReelMinigameEscapeTime
      2 or 30 is used as 4 or 10; ReelMinigameSnapRodDamage 500 as 150;
      MinWaterDepth 50 as 30.
    - Drying rack: build a rack from six Badly Damaged long sticks and a
      pristine kit: it stands Badly Damaged, and dismantles into a Badly
      Damaged kit and sticks. A kit crafted from a damaged stick and a pristine
      rope comes out in between. Wet sticks packed up from a site or a rack
      come back wet. "Assemble drying rack" doesn't show with anything in the
      hands. Placing the kit: once the site appears, the kit is no longer seen
      in the hands, by the placer or anyone nearby.
    - Escape subtitle in Czech, German, Russian, Polish, Italian and Portuguese
      says the hook stayed on, not the bait.
    - Fish boards (geb_fishmount.c): with a board in a barrel's cargo, drop a
      fish on the barrel's header in the vicinity panel: it goes into the
      cargo, never onto the board, and it can't be dragged onto that board
      either. Park a car holding a mounted board in Expansion's virtual
      garage and take it out again: the fish is still on the board.
182. (2026-12-16) Swaps into filtered containers (players: "the minnow bucket
    drops inventory after login"). Never run in game.
    - Hold a knife (or a fillet) and take a minnow from the Bait Bucket into
      the hands: the swap is refused, and the knife never goes into the
      bucket. Dragging the knife onto a minnow inside the bucket is refused
      too. Swapping a minnow for a crayfish still works.
    - The same in a tackle box (a cooked fish onto a lure), the cooler (a
      knife onto a fillet), the Worm Container and the Bug Catcher.
    - Log out and back in with a bucket of minnows and crayfish: nothing
      falls out. Ruin the bucket and relog: its contents drop, as vanilla's
      ruined containers' do.
