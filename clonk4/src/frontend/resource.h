//{{NO_DEPENDENCIES}}
// Microsoft Developer Studio generated include file.
// Used by Clonk4.rc
//
/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* Resource IDs. The 1998 resources were compiled twice: the German set into
   Clonk4.exe and each language into a C4Lng*.dll (US: C4LngUS.dll), which
   InitInstance makes the MFC resource handle (AfxSetResourceHandle). Both
   sets use the same IDs. Port: they are not compiled in; the mini MFC loads
   dialogs, menus, strings, bitmaps, icons, cursors and the WAVE from the
   language DLL (or Clonk4.exe) at runtime with its PE resource reader.

   The names are invented (the .rc is lost); they are chosen from the
   control texts and from what the code does with them. Standard IDs (IDOK,
   IDCANCEL, IDC_STATIC, ID_APP_ABOUT, ID_HELP_FINDER ...) come from the
   mini MFC headers. */

#pragma once

//------------------------------------ Dialogs ------------------------------------

#define IDD_ABOUT                       125
#define IDD_CLONKPROPERTIES             126
#define IDD_DISASTERS                   127
#define IDD_ENVIRONMENT                 128
#define IDD_EQUIPMENT                   129
#define IDD_GAMERULES                   130
#define IDD_LANDSCAPE                   131
#define IDD_WEATHER                     132
#define IDD_GROUPEDITOR                 133 // "Gruppendateieditor", never created in 4.07
#define IDD_INTRO                       134
#define IDD_ERROR                       135
#define IDD_MAIN                        136
#define IDD_RANKNAME                    137
#define IDD_PROGRAM                     138
#define IDD_GRAPHICS                    139
#define IDD_KEYBOARD                    140
#define IDD_MODE                        141
#define IDD_GAMEPAD                     142
#define IDD_SOUND                       143
#define IDD_PLAYERROSTER                144
#define IDD_CREW                        145
#define IDD_PROMOTION                   146
#define IDD_PLAYER                      147 // has a DLGINIT resource (colour/control combo strings)
#define IDD_MESSAGE                     148
#define IDD_REGISTRATION                149
#define IDD_EXTENSIONREG                150
#define IDD_ROUNDSELECT                 151
#define IDD_ROUNDEVALUATION             152
#define IDD_UNITSELECT                  153
#define IDD_PRO                         158
#define IDD_REGCODE                     162 // registration-code generator, never created in 4.07

//------------------------- Menus, icons, cursors, sounds -------------------------

#define IDR_CONTEXTMENUS                154 // popups: 0 PlayerList, 1 RoundTree, 2 CrewList, 3 UnitList
#define IDR_MAINFRAME                   155 // application icon (CMainDlg::OnInitDialog loads icon 0x9b)
#define IDR_MAINMENU                    156 // &Options, &Developer, &Help
#define IDR_WAVE_CLICK                  157 // WAVE: button click (g_ClickSound, CBitmapButtonEx)
#define IDC_CURSOR_GROUPEDITOR          1158 // 4.07?: cursor in the group file editor's ID range; not loaded by any code found

//------------------------------------ Bitmaps ------------------------------------

#define IDB_BUTTON                      100 // 160x48 button skin (app+0x15c, CBitmapButtonEx)
#define IDB_BACKGROUND                  101 // 128x128 dialog background (app+0x16c)
#define IDB_TAB                         102 // 320x240 tab skin (app+0x14c, CMainTabCtrl, page backgrounds)
#define IDB_MAINBACKGROUND              103 // 870x98 wood, CMainDlg background
#define IDB_RANKICONS                   104 // 24 rank icons, 16 px (app+0x184)
#define IDB_CREWSTATE                   105 // 3 crew state icons, 16 px (CCrewPage)
#define IDB_CONTROLICONS                106 // keyboard 1-4 / game pad, 80x36 (player page control combo)
#define IDB_RULEICONS                   107 // 8 icons, 32 px (app+0x17c, game rules page)
#define IDB_KEYICONS                    108 // 10 key command icons, 32 px (keyboard and game pad pages)
#define IDB_COLORFLAGS                  109 // 4 flags, 48x36 (player page colour combo)
#define IDB_PLAYERSTATE                 110 // 3 player state icons, 16 px (CPlayerRosterPage)
#define IDB_SCENARIOICONS               111 // 43 scenario/folder icons, 16 px (round tree, Pro page icon combo)
#define IDB_TABICONS                    112 // 13 tab icons, 16 px (CMainDlg, COptionsSheet, CPlayerSheet)
#define IDB_PALETTE                     113 // 1x1, only its 256-colour palette is used (app+0x1ac)
#define IDB_CLIMATE                     114 // weather: average temperature (1335)
#define IDB_LIGHTNING                   115 // weather: lightning (1338)
#define IDB_METEORITE                   116 // disasters: meteorites (1049)
#define IDB_EARTHQUAKE                  117 // disasters: earthquakes (1052)
#define IDB_RAIN                        118 // weather: rain (1341)
#define IDB_SEASON                      119 // weather: starting season (1344)
#define IDB_VOLCANO                     120 // disasters: volcanoes (1055)
#define IDB_WIND                        121 // weather: wind (1347)
#define IDB_YEARSPEED                   122 // weather: time scale (1350)
#define IDB_INTRO                       123 // 550x413 intro picture (CIntroDlg)
#define IDB_IDLISTHEADER                124 // 23x51 +/-/add buttons (CIDListHeader)
#define IDB_ABOUT                       159 // 320x240 about picture (CAboutDlg)
#define IDB_PROMOTION                   163 // 350x300 promotion picture (CPromotionDlg)
// 30996 is MFC's own AFX_IDB_CHECKLISTBOX_95 (CCheckListBox check marks)

//------------------------------- Menu commands -----------------------------------

#define ID_DEVELOPER_GROUPEDITOR        32773 // &Group File Editor... (empty handler)
#define ID_OPTIONS_IMPORTCLONK3         32774 // Import Clonk 3 &Players...
#define ID_OPTIONS_OPTIONS              32775 // &Options...
#define ID_OPTIONS_REGISTER             32776 // &Register Clonk 4...
#define ID_OPTIONS_REGISTEREXTENSION    32777 // extension pack registration (no menu item)
#define ID_ROUND_OPTIONS                32778 // RoundTree: &Round Options...
#define ID_ROUND_START                  32779 // RoundTree: &Start
#define ID_DEVELOPER_TEST               32780 // &Test (empty handler)
#define ID_UNITLIST_ADD                 32781 // UnitList: &Add...
#define ID_UNITLIST_DELETE              32782 // UnitList: &Delete
#define ID_UNITLIST_DECREASE            32783 // UnitList: -
#define ID_UNITLIST_INCREASE            32784 // UnitList: +
#define ID_DEVELOPER_MUESLISCRAMBLER    32785 // &MüsliScrambler... (empty handler)
#define ID_DEVELOPER_OBJECTMANAGER      32786 // &Object Manager... (empty handler)
// PlayerList and CrewList popups reuse the button IDs (IDC_ROSTER_*, IDC_CREW_*),
// RoundTree's &Delete is IDC_ROUNDS_DELETE.

//------------------------------- Dialog controls ---------------------------------

// 126 Clonk properties (CClonkPropertiesDlg)
#define IDC_CLONK_BREATH                 1007 // bar
#define IDC_CLONK_BREATH_LABEL           1008 // Breath:
#define IDC_CLONK_CANCONSTRUCT           1009 // check Build
#define IDC_CLONK_CANCHOP                1010 // check Chop
#define IDC_CLONK_CANDIG                 1011 // check Dig
#define IDC_CLONK_DIG                    1012 // bar
#define IDC_CLONK_DIG_LABEL              1013 // Dig:
#define IDC_CLONK_CANSWIMDIG             1014 // check dig under water
#define IDC_CLONK_FIGHT                  1015 // bar
#define IDC_CLONK_FIGHT_LABEL            1016 // Fight:
#define IDC_CLONK_CANHANGLE              1017 // check Hangle
#define IDC_CLONK_HANGLE                 1018 // bar
#define IDC_CLONK_HANGLE_LABEL           1019 // Hangle:
#define IDC_CLONK_JUMP                   1020 // bar
#define IDC_CLONK_JUMP_LABEL             1021 // Jump:
#define IDC_CLONK_MAGIC                  1022 // bar
#define IDC_CLONK_MAGIC_LABEL            1023 // Magic:
#define IDC_CLONK_NAME                   1024 // name edit
#define IDC_CLONK_SKILLS_LABEL           1025 // Skills:
#define IDC_CLONK_PUSH                   1026 // bar
#define IDC_CLONK_PUSH_LABEL             1027 // Push:
#define IDC_CLONK_RANK                   1028 // rank edit
#define IDC_CLONK_RANKICON               1029 // rank icon
#define IDC_CLONK_RANK_SPIN              1030 // up-down
#define IDC_CLONK_RANK_LABEL             1031 // +Rank:
#define IDC_CLONK_RANKNAME               1032 // rank name
#define IDC_CLONK_CANSCALE               1033 // check Scale
#define IDC_CLONK_SCALE                  1034 // bar
#define IDC_CLONK_SCALE_LABEL            1035 // Scale:
#define IDC_CLONK_ENERGY                 1036 // bar
#define IDC_CLONK_ENERGY_LABEL           1037 // Energy:
#define IDC_CLONK_SWIM                   1038 // bar
#define IDC_CLONK_SWIM_LABEL             1039 // Swim:
#define IDC_CLONK_THROW                  1040 // bar
#define IDC_CLONK_THROW_LABEL            1041 // Throw:
#define IDC_CLONK_WALK                   1042 // bar
#define IDC_CLONK_WALK_LABEL             1043 // Walk:
#define IDC_CLONK_TYPEEXPERIENCE         1371 // 'Type: %s, Experience: %d'
#define IDC_CLONK_PROMOTION              1372 // 'Promotion to %s at %d.'

// 127 Disasters (CDisastersPage)
#define IDC_DISASTERS_METEORITE_ICON     1049
#define IDC_DISASTERS_METEORITE          1050 // slider
#define IDC_DISASTERS_METEORITE_LABEL    1051 // &Meteorites:
#define IDC_DISASTERS_EARTHQUAKE_ICON    1052
#define IDC_DISASTERS_EARTHQUAKE         1053 // slider
#define IDC_DISASTERS_EARTHQUAKE_LABEL   1054 // &Earthquakes:
#define IDC_DISASTERS_VOLCANO_ICON       1055
#define IDC_DISASTERS_VOLCANO            1056 // slider
#define IDC_DISASTERS_VOLCANO_LABEL      1057 // &Volcanoes:

// 128 Environment (CEnvironmentPage)
#define IDC_ENV_ANIMALS_HEADER           1058
#define IDC_ENV_ANIMALS                  1059 // ID list
#define IDC_ENV_ANIMALS_LABEL            1060 // &Animals:
#define IDC_ENV_INEARTH_HEADER           1061
#define IDC_ENV_INEARTH                  1062 // ID list
#define IDC_ENV_INEARTHLEVEL             1063 // slider
#define IDC_ENV_INEARTH_LABEL            1064 // &Objects in earth:
#define IDC_ENV_INEARTHLEVEL_LABEL       1065 // Objects in earth level:
#define IDC_ENV_NESTS_HEADER             1066
#define IDC_ENV_NESTS                    1067 // ID list
#define IDC_ENV_NESTS_LABEL              1068 // &Nests:
#define IDC_ENV_VEGETATION_HEADER        1069
#define IDC_ENV_VEGETATION               1070 // ID list
#define IDC_ENV_VEGLEVEL                 1071 // slider
#define IDC_ENV_VEGETATION_LABEL         1072 // &Vegetation types:
#define IDC_ENV_VEGLEVEL_LABEL           1073 // Vegetation level:

// 129 Equipment (CEquipmentPage)
#define IDC_EQUIP_BUILDINGS_HEADER       1074
#define IDC_EQUIP_BUILDINGS              1075 // ID list
#define IDC_EQUIP_BUILDINGS_LABEL        1076 // Buildings:
#define IDC_EQUIP_PRODUCABLE_HEADER      1077
#define IDC_EQUIP_PRODUCABLE             1078 // ID list
#define IDC_EQUIP_PRODUCABLE_LABEL       1079 // Producable objects:
#define IDC_EQUIP_PURCHASABLE_HEADER     1080
#define IDC_EQUIP_PURCHASABLE            1081 // ID list
#define IDC_EQUIP_PURCHASABLE_LABEL      1082 // Purchasable objects:
#define IDC_EQUIP_CREW                   1083 // crew edit
#define IDC_EQUIP_CREW_ICON              1084
#define IDC_EQUIP_CREW_SPIN              1085
#define IDC_EQUIP_CREW_LABEL             1086 // &Crew:
#define IDC_EQUIP_MATERIAL_HEADER        1087
#define IDC_EQUIP_MATERIAL               1088 // ID list (equipment)
#define IDC_EQUIP_MATERIAL_LABEL         1089 // Equipment:
#define IDC_EQUIP_PLAYER1                1090 // radio Player &1 (group 1090..1094)
#define IDC_EQUIP_PLAYER2                1091 // Player &2
#define IDC_EQUIP_PLAYER3                1092 // Player &3
#define IDC_EQUIP_PLAYER4                1093 // Player &4
#define IDC_EQUIP_ALLPLAYERS             1094 // &All players
#define IDC_EQUIP_SETTINGSFOR_LABEL      1095 // Settings for:
#define IDC_EQUIP_STARTX                 1096 // edit
#define IDC_EQUIP_STARTX_LABEL           1097 // Start &X:
#define IDC_EQUIP_STARTY                 1098 // edit
#define IDC_EQUIP_STARTY_LABEL           1099 // Start &Y:
#define IDC_EQUIP_RESUPPLY_HEADER        1100
#define IDC_EQUIP_RESUPPLY               1101 // ID list
#define IDC_EQUIP_RESUPPLY_LABEL         1102 // Resupply of purchasable objects:
#define IDC_EQUIP_VEHICLES_HEADER        1103
#define IDC_EQUIP_VEHICLES               1104 // ID list
#define IDC_EQUIP_VEHICLES_LABEL         1105 // Vehicles:
#define IDC_EQUIP_WEALTH                 1106 // edit
#define IDC_EQUIP_WEALTH_ICON            1107
#define IDC_EQUIP_WEALTH_SPIN            1108
#define IDC_EQUIP_WEALTH_LABEL           1109 // &Wealth:

// 130 Game rules (CGameRulesPage)
#define IDC_GAME_KILLCAPTAIN             1124 // radio Kill the captain (group 1124..1126)
#define IDC_GAME_ELIMINATECREW           1125 // Eliminate crew
#define IDC_GAME_CAPTUREFLAG             1126 // Capture the flag
#define IDC_GAME_ELIMINATION_ICON        1127
#define IDC_GAME_ELIMINATION_LABEL       1128 // Player elimination:
#define IDC_GAME_GOLDMINE                1129 // radio Goldmine
#define IDC_GAME_MONSTERKILL             1130 // radio Monsterkill
#define IDC_GAME_NOGOAL                  1131 // radio No goal (group 1131,1129,1130,1133,1368)
#define IDC_GAME_GOAL_ICON               1132
#define IDC_GAME_ECONOMY                 1133 // radio Economy score:
#define IDC_GAME_VALUEGAIN               1134 // economy score edit
#define IDC_GAME_VALUEGAIN_SPIN          1135
#define IDC_GAME_GOAL_LABEL              1136 // Cooperative/single game goal:
#define IDC_GAME_COOPERATIVE             1137 // radio &Cooperative/single (group 1137,1138,1141)
#define IDC_GAME_MELEE                   1138 // &Melee
#define IDC_GAME_MODE_ICON               1139
#define IDC_GAME_MODE_LABEL              1140 // Game mode:
#define IDC_GAME_TEAMWORK                1141 // Melee &teamwork
#define IDC_GAME_NEEDMATERIAL            1142 // Construction demands material
#define IDC_GAME_NEEDENERGY              1143 // Machines demand energy
#define IDC_GAME_REALISM_ICON            1144
#define IDC_GAME_SNOWIN                  1145 // Structures snow in
#define IDC_GAME_REALISM_LABEL           1146 // Realism:
#define IDC_GAME_RULES_ICON              1147
#define IDC_GAME_REMOVEFLAG              1148 // Flag is removeable
#define IDC_GAME_RULES_LABEL             1149 // Rule set:
#define IDC_GAME_SURRENDER               1150 // Surrender is allow(ed)
#define IDC_GAME_EXTENDED                1368 // radio Extended
#define IDC_GAME_AVERAGESCORE            1386 // Share cooperative score

// 131 Landscape (CLandscapePage)
#define IDC_LAND_AMPLITUDE               1164 // slider
#define IDC_LAND_AMPLITUDE_LABEL         1165 // &Amplitude:
#define IDC_LAND_PREVIEW                 1166 // map preview
#define IDC_LAND_MAPTYPE_LABEL           1167 // Dynamic/static map:
#define IDC_LAND_CLEARMAP                1168 // Clear map
#define IDC_LAND_HEIGHT                  1169 // slider
#define IDC_LAND_HEIGHT_LABEL            1170 // &Height:
#define IDC_LAND_LOADMAP                 1171 // &Load map...
#define IDC_LAND_BOTTOMOPEN              1172 // &Bottom open
#define IDC_LAND_TOPOPEN                 1173 // &Top open
#define IDC_LAND_PERIOD                  1174 // slider
#define IDC_LAND_PERIOD_LABEL            1175 // Per&iod:
#define IDC_LAND_PHASE                   1176 // slider
#define IDC_LAND_PHASE_LABEL             1177 // &Phase:
#define IDC_LAND_SCALEWIDTH              1178 // Scale width to player number
#define IDC_LAND_PREVIEW1                1179 // radio &1 Player (group 1179..1182)
#define IDC_LAND_PREVIEW2                1180 // &2 Player
#define IDC_LAND_PREVIEW3                1181 // &3 Player
#define IDC_LAND_PREVIEW4                1182 // &4 Player
#define IDC_LAND_PREVIEWFOR_LABEL        1183 // Preview for:
#define IDC_LAND_RANDOM                  1185 // slider
#define IDC_LAND_RANDOM_LABEL            1186 // &Random:
#define IDC_LAND_LAYERS                  1187 // check Layers
#define IDC_LAND_SCREENSIZE              1188 // check Screen size
#define IDC_LAND_DETAILS_LABEL           1189 // Details:
#define IDC_LAND_WATERLEVEL              1190 // slider
#define IDC_LAND_WATERLEVEL_LABEL        1191 // &Water level:
#define IDC_LAND_WIDTH                   1192 // slider
#define IDC_LAND_WIDTH_LABEL             1193 // &Width:
#define IDC_LAND_ZOOM                    1194 // slider
#define IDC_LAND_ZOOM_LABEL              1195 // &Zoom:

// 132 Weather (CWeatherPage)
#define IDC_WEATHER_CLIMATE_ICON         1335
#define IDC_WEATHER_CLIMATE              1336 // slider
#define IDC_WEATHER_CLIMATE_LABEL        1337 // &Average temperature:
#define IDC_WEATHER_LIGHTNING_ICON       1338
#define IDC_WEATHER_LIGHTNING            1339 // slider
#define IDC_WEATHER_LIGHTNING_LABEL      1340 // &Lightning:
#define IDC_WEATHER_RAIN_ICON            1341
#define IDC_WEATHER_RAIN                 1342 // slider
#define IDC_WEATHER_RAIN_LABEL           1343 // &Rain:
#define IDC_WEATHER_SEASON_ICON          1344
#define IDC_WEATHER_SEASON               1345 // slider
#define IDC_WEATHER_SEASON_LABEL         1346 // &Starting season and time scale:
#define IDC_WEATHER_WIND_ICON            1347
#define IDC_WEATHER_WIND                 1348 // slider
#define IDC_WEATHER_WIND_LABEL           1349 // &Wind:
#define IDC_WEATHER_YEARSPEED_ICON       1350
#define IDC_WEATHER_YEARSPEED            1351 // slider (time scale)

// 133 Group file editor (never created)
#define IDC_GROUPEDIT_NAME               1151 // 'als/zu:' edit
#define IDC_GROUPEDIT_ADD                1152 // Hinzufügen...
#define IDC_GROUPEDIT_DELETE             1153 // Löschen
#define IDC_GROUPEDIT_LIST               1154
#define IDC_GROUPEDIT_EXTRACT            1155 // Extrahieren...
#define IDC_GROUPEDIT_OPEN               1156 // Öffnen...
#define IDC_GROUPEDIT_RENAME             1157 // Umbenennen

// 134 Intro (CIntroDlg)
#define IDC_INTRO_MELEEDEMO              1159 // &Melee-Demo
#define IDC_INTRO_SETTLEDEMO             1160 // Settle-&Demo
#define IDC_INTRO_STARTGAME              1161 // &Start game
#define IDC_INTRO_WELCOME                1162 // &Welcome

// 135 Error (CErrorDlg)
#define IDC_ERROR_LOG                    1163 // log edit

// 136 Main (CMainDlg)
#define IDC_MAIN_PREVIOUS                1196 // <- Previous
#define IDC_MAIN_NEXT                    1197 // Next ->
#define IDC_MAIN_RECORD                  1198 // +Record
#define IDC_MAIN_SAVE                    1199 // S&ave...
#define IDC_MAIN_START                   1200 // &Start
#define IDC_MAIN_TAB                     1201 // MainTab

// 137 New rank name (CRankNameDlg)
#define IDC_RANKNAME_NAME                1202 // edit
#define IDC_RANKNAME_PROMPT              1203 // Please enter a new rank name:

// 138 Program (CProgramPage)
#define IDC_PROGRAM_FEFONTNAME           1208 // frontend font name
#define IDC_PROGRAM_FEFONTDEFAULT        1209 // &Default
#define IDC_PROGRAM_FEFONTLOAD           1210 // &Load...
#define IDC_PROGRAM_FEFONTSIZE           1211 // hidden size edit
#define IDC_PROGRAM_LANGUAGE             1237 // combo
#define IDC_PROGRAM_RXFONTNAME           1258 // game font name
#define IDC_PROGRAM_RXFONTDEFAULT        1259 // Default
#define IDC_PROGRAM_RXFONTLOAD           1260 // Load...
#define IDC_PROGRAM_RXFONTSIZE           1261 // hidden size edit
#define IDC_PROGRAM_SHOWDLGS             1263 // check list

// 139 Graphics (CGraphicsPage)
#define IDC_GRAPHICS_ANNOUNCEDEATH       1204 // Deaths
#define IDC_GRAPHICS_ANNOUNCENOENTRY     1205 // No entrance
#define IDC_GRAPHICS_ANNOUNCESTUCK       1206 // Stuck objects
#define IDC_GRAPHICS_COLORANIMATION      1207 // Color animation
#define IDC_GRAPHICS_LARGESKYDEFS        1238 // Use high resolution backgrounds
#define IDC_GRAPHICS_MERGESPLITSCREENS   1239 // Join splitscreens
#define IDC_GRAPHICS_RES320              1254 // radio 320x200 (group 1254..1257)
#define IDC_GRAPHICS_RES640              1255 // &640x480
#define IDC_GRAPHICS_RES800              1256 // &800x600
#define IDC_GRAPHICS_RES1024             1257 // &1024x768
#define IDC_GRAPHICS_BASECOMMANDS        1262 // Show base commands
#define IDC_GRAPHICS_SMOKEON             1264 // radio &On (group 1264..1266)
#define IDC_GRAPHICS_SMOKEAUTO           1265 // A&utomatic
#define IDC_GRAPHICS_SMOKEOFF            1266 // &Off
#define IDC_GRAPHICS_TRACKPROJECTILES    1275 // Track projectiles

// 140 Keyboard (CKeyboardPage); the icon statics are shared with the game pad page
#define IDC_KEYBOARD_BLOCK1              1212 // radio Block &1 (group 1212..1215)
#define IDC_KEYBOARD_BLOCK2              1213 // Block &2
#define IDC_KEYBOARD_BLOCK3              1214 // Block &3
#define IDC_KEYBOARD_BLOCK4              1215 // Block &4
#define IDC_KEYBOARD_DEFAULT             1216 // Set to default
#define IDC_KEY1                         1217 // hotkey Select left (Key1)
#define IDC_KEY10                        1218 // hotkey Menu (Key10)
#define IDC_KEYICON10                    1219 // icon Menu (also game pad page)
#define IDC_KEYICON1                     1220 // icon Select left (also game pad page)
#define IDC_KEY2                         1221 // hotkey Select (Key2)
#define IDC_KEYICON2                     1222 // icon Select
#define IDC_KEY3                         1223 // hotkey Select right (Key3)
#define IDC_KEYICON3                     1224 // icon Select right
#define IDC_KEY4                         1225 // hotkey Throw (Key4)
#define IDC_KEYICON4                     1226 // icon Throw
#define IDC_KEY5                         1227 // hotkey Up / Jump (Key5)
#define IDC_KEYICON5                     1228 // icon Up / Jump
#define IDC_KEY6                         1229 // hotkey Dig (Key6)
#define IDC_KEYICON6                     1230 // icon Dig
#define IDC_KEY7                         1231 // hotkey Left (Key7)
#define IDC_KEYICON7                     1232 // icon Left
#define IDC_KEY8                         1233 // hotkey Down / Stop (Key8)
#define IDC_KEYICON8                     1234 // icon Down / Stop
#define IDC_KEY9                         1235 // hotkey Right (Key9)
#define IDC_KEYICON9                     1236 // icon Right

// 141 Mode (CModePage)
#define IDC_MODE_ADVANCED                1240 // &Advanced
#define IDC_MODE_PRO                     1241 // &Pro
#define IDC_MODE_BEGINNER                1242 // radio &Beginner (group 1242,1240,1241)

// 142 Game pad (CGamePadPage)
#define IDC_PAD_KEY1                     1243 // Select left button (1-10)
#define IDC_PAD_KEY10                    1244 // Menu button
#define IDC_PAD_KEY2                     1245 // Select button
#define IDC_PAD_KEY3                     1246 // Select right button
#define IDC_PAD_KEY4                     1247 // Throw button
#define IDC_PAD_KEY5                     1248 // Up / Jump (read-only, "Game pad")
#define IDC_PAD_KEY6                     1249 // Dig button
#define IDC_PAD_KEY7                     1250 // Left (read-only)
#define IDC_PAD_KEY8                     1251 // Down / Stop (read-only)
#define IDC_PAD_KEY9                     1252 // Right (read-only)
#define IDC_PAD_TEST                     1253 // Test

// 143 Sound (CSoundPage)
#define IDC_SOUND_FEMUSIC                1267 // Musi&c (frontend)
#define IDC_SOUND_FESAMPLES              1268 // Sound e&ffects (frontend)
#define IDC_SOUND_LOOPS                  1269 // &Looping sounds
#define IDC_SOUND_MUSIC                  1270 // &Music (game)
#define IDC_SOUND_SOUND                  1271 // &Sound effects (game)
#define IDC_SOUND_SPEECH                 1272 // Sp&eech
#define IDC_SOUND_SUBTITLES              1273 // &Captions
#define IDC_SOUND_VOLUME                 1274 // &Volume control

// 144 Player roster (CPlayerRosterPage); 1290 also on the player page
#define IDC_ROSTER_DELETE                1282 // &Delete (also PlayerList menu)
#define IDC_ROSTER_LIST                  1283 // PlayerList
#define IDC_ROSTER_NEW                   1285 // &New (also PlayerList menu)
#define IDC_ROSTER_PARTICIPATION         1286 // P&articipation (also PlayerList menu)
#define IDC_PORTRAIT                     1290 // portrait frame (roster and player page)
#define IDC_ROSTER_PROPERTIES            1292 // &Properties (also PlayerList menu)

// 145 Crew (CCrewPage)
#define IDC_CREW_RETIRE                  1044 // &Retire (also CrewList menu)
#define IDC_CREW_LIST                    1045
#define IDC_CREW_RECRUIT                 1046 // +Recruit
#define IDC_CREW_PARTICIPATION           1047 // P&articipation (also CrewList menu)
#define IDC_CREW_PROPERTIES              1048 // &Properties (also CrewList menu)

// 146 Player promotion (CPromotionDlg)
#define IDC_PROMOTION_COMMENT            1312 // edit
#define IDC_PROMOTION_COMMENT_LABEL      1313 // &Comment:
#define IDC_PROMOTION_TEXT               1314 // '%s is promoted to %s...'

// 147 Player (CPlayerPage)
#define IDC_PLAYER_COLOR                 1276 // icon combo
#define IDC_PLAYER_COLOR_LABEL           1277 // &Color:
#define IDC_PLAYER_COMMENT_LABEL         1278 // Comment:
#define IDC_PLAYER_COMMENT               1279
#define IDC_PLAYER_CONTROL               1280 // icon combo
#define IDC_PLAYER_CONTROL_LABEL         1281 // C&ontrol:
#define IDC_PLAYER_NAME                  1284 // edit
#define IDC_PLAYER_TIME_LABEL            1287 // Playing time:
#define IDC_PLAYER_TIME                  1288
#define IDC_PLAYER_CLEARPORTRAIT         1289 // Clear portrait
#define IDC_PLAYER_LOADPORTRAIT          1291 // Load portrait...
#define IDC_PLAYER_RANK                  1293 // edit
#define IDC_PLAYER_RANK_SPIN             1294
#define IDC_PLAYER_RANK_LABEL            1295 // +Rank:
#define IDC_PLAYER_RANKNAME              1296 // rank name
#define IDC_PLAYER_LOST_LABEL            1297 // Rounds lost:
#define IDC_PLAYER_LOST                  1298
#define IDC_PLAYER_ROUNDS_LABEL          1299 // Total rounds:
#define IDC_PLAYER_ROUNDS                1300
#define IDC_PLAYER_WON_LABEL             1301 // Rounds won:
#define IDC_PLAYER_WON                   1302
#define IDC_PLAYER_SCORE_LABEL           1303 // Score:
#define IDC_PLAYER_SCORE                 1304
#define IDC_PLAYER_POSITION1             1305 // radio side (group 1305..1308)
#define IDC_PLAYER_POSITION2             1306
#define IDC_PLAYER_POSITION3             1307
#define IDC_PLAYER_POSITION4             1308
#define IDC_PLAYER_LEFT_LABEL            1309 // left
#define IDC_PLAYER_RIGHT_LABEL           1310 // right
#define IDC_PLAYER_SIDE_LABEL            1311 // &Side:

// 148 Message (CMessageDlg)
#define IDC_MESSAGE_DONTSHOW             1315 // Don't display this message again
#define IDC_MESSAGE_ICON                 1316
#define IDC_MESSAGE_TEXT                 1317

// 149 Registration (CRegistrationDlg)
#define IDC_REG_CODE                     1318 // edit
#define IDC_REG_CODE_LABEL               1319 // &Registration code:
#define IDC_REG_NAME                     1320 // edit
#define IDC_REG_NAME_LABEL               1321 // &Name:

// 150 Extension pack registration (CExtensionRegDlg)
#define IDC_EXTREG_CODE                  1006 // edit
#define IDC_EXTREG_HELP                  1369 // &Help

// 151 Round selection (CRoundSelectPage)
#define IDC_ROUNDS_DELETE                1322 // &Delete (also RoundTree menu)
#define IDC_ROUNDS_DESCFULL              1323 // hidden frame 175,5,150x195: 4.07? the description rect when there is no title picture
#define IDC_ROUNDS_DESC                  1324 // rich edit
#define IDC_ROUNDS_LINE                  1325 // hidden 55x1 line; 4.07? not read by the code found
#define IDC_ROUNDS_TITLEFRAME            1327 // hidden frame 175,95,155x15: 4.07? used for the description rect next to the picture
#define IDC_ROUNDS_RELOAD                1328 // &Reload
#define IDC_ROUNDS_TITLE                 1329 // title picture
#define IDC_ROUNDS_TREE                  1330 // RoundTree

// 152 Round evaluation (CRoundEvaluationDlg)
#define IDC_EVAL_PROPERTIES1             1110 // Properties
#define IDC_EVAL_PORTRAIT1               1111
#define IDC_EVAL_TEXT1                   1112
#define IDC_EVAL_PROPERTIES2             1113
#define IDC_EVAL_PORTRAIT2               1114
#define IDC_EVAL_TEXT2                   1115
#define IDC_EVAL_PROPERTIES3             1116
#define IDC_EVAL_PORTRAIT3               1117
#define IDC_EVAL_TEXT3                   1118
#define IDC_EVAL_PROPERTIES4             1119
#define IDC_EVAL_PORTRAIT4               1120
#define IDC_EVAL_TEXT4                   1121
#define IDC_EVAL_INFO                    1122 // 'Time: %s'
#define IDC_EVAL_ROUND                   1123 // 'Round: %s'

// 153 Objects (CUnitSelectDlg)
#define IDC_UNITS_LIST                   1331
#define IDC_UNITS_ICONS                  1332 // radio &Icons (group 1332,1333)
#define IDC_UNITS_DETAILS                1333 // &Details
#define IDC_UNITS_VIEW_LABEL             1334 // View:

// 158 Pro (CProPage)
#define IDC_PRO_SKY                      1352 // default sky
#define IDC_PRO_LIQUID                   1353
#define IDC_PRO_PRECIPITATION            1354
#define IDC_PRO_ENABLEROUNDOPTIONS       1355 // &Allow round options
#define IDC_PRO_VERSION1                 1356
#define IDC_PRO_VERSION2                 1357
#define IDC_PRO_VERSION3                 1358
#define IDC_PRO_MAXPLAYER                1360
#define IDC_PRO_LEFTOPEN                 1361
#define IDC_PRO_RIGHTOPEN                1362
#define IDC_PRO_AUTOSCANSIDEOPEN         1363 // Auto
#define IDC_PRO_CREATEOBJECTS            1365 // ID list
#define IDC_PRO_CLEAROBJECTS             1366 // ID list
#define IDC_PRO_CLEARMATERIAL            1367 // Remove these layers
#define IDC_PRO_LAYERS                   1379 // underground layers
#define IDC_PRO_ICON                     1384 // icon combo
#define IDC_PRO_VERSION_LABEL            1388 // Required &version:
#define IDC_PRO_FILES                    1393 // list
#define IDC_PRO_ADDFILE                  1394 // &Add...
#define IDC_PRO_DELETEFILE               1395 // &Delete

// 162 Registration code generator (CRegCodeDlg, never created)
#define IDC_REGCODE_TEXT                 1380 // input
#define IDC_REGCODE_SCRAMBLED            1381 // ScrambleString(text, key)
#define IDC_REGCODE_KEY                  1382 // input
#define IDC_REGCODE_CHECK                1383 // UnscrambleString(scrambled, key)
#define IDC_REGCODE_UNSCRAMBLED          1385 // UnscrambleString(text, key)

//------------------------------------ Strings ------------------------------------
// The string table (US texts). 57484 is not used.

#define IDS_APP_TITLE                    57344 // Clonk 4
#define IDS_ABOUTBOX                     57345 // &About Clonk 4...
#define IDS_ANNOUNCE_DEATHS              57346 // Deaths
#define IDS_ANNOUNCE_NOENTRY             57347 // Entrance blocked
#define IDS_ANNOUNCE_STUCK               57348 // Stuck objects
#define IDS_COLUMN_AUTHOR                57349 // Author
#define IDS_COLUMN_COMMENT               57350 // Comment
#define IDS_ERR_NOMORECHEESE             57351 // +++?????+++ Kein-Käse-mehr-Fehler. System Reset.
#define IDS_COLUMN_DEATHS                57352 // Deaths
#define IDS_CLONKRANKS                   57353 // Clonk|Ensign|Lieutenant|Captain|Major|Lieutenant Colonel|...
#define IDS_NEWRANK                      57354 // New Rank
#define IDS_PLAYERRANKS                  57355 // Novice|Beginner|Adept|Ensign|Lieutenant|Captain|Major|Lie...
#define IDS_OBJECT_DELETED               57356 // !!! Objekt ist eigentlich gelöscht  !!!
#define IDS_COLUMN_DESCRIPTION           57357 // Description
#define IDS_TAB_DISASTERS                57358 // Disasters
#define IDS_TAB_ANIMALS                  57359 // Animals
#define IDS_TAB_ENVIRONMENT              57360 // Environment
#define IDS_TAB_EQUIPMENT                57361 // Equipment
#define IDS_TAB_GAME                     57362 // Game
#define IDS_TAB_LANDSCAPE                57363 // Landscape
#define IDS_FILE_EDITROUNDTMP            57364 // ~EditRound.tmp
#define IDS_FILE_EDITROUND               57365 // ~EditRound.c4s
#define IDS_TAB_WEATHER                  57366 // Weather
#define IDS_NONAME                       57367 // Noname
#define IDS_ROUNDTITLE                   57368 // Round title
#define IDS_IDLIST_ANIMALS               57369 // Animals
#define IDS_IDLIST_INEARTH               57370 // Objects underground
#define IDS_IDLIST_NESTS                 57371 // Nests
#define IDS_IDLIST_VEGETATION            57372 // Vegetation
#define IDS_IDLIST_BUILDINGS             57373 // Structures
#define IDS_IDLIST_KNOWLEDGE             57374 // Construction plans
#define IDS_IDLIST_HOMEBASEMATERIAL      57375 // Home base material
#define IDS_IDLIST_MATERIAL              57376 // Material
#define IDS_IDLIST_HOMEBASEPRODUCTION    57377 // Home base production
#define IDS_IDLIST_VEHICLES              57378 // Vehicles
#define IDS_EVAL_PLAYER                  57379 // %s\n%s\n\nValue: %d\nBonus: %d\nLevel: %d%%\n\nScore: %d
#define IDS_EVAL_TIME                    57380 // Time: %s
#define IDS_EVAL_ROUND                   57381 // Round: %s
#define IDS_COLUMN_EXPERIENCE            57382 // Experience
#define IDS_FILTER_ALL                   57383 // All Files (*.*)|*.*||
#define IDS_FILTER_GROUPS                57384 // Group file (.c4g, .c4p, .c4s, .c4f, .c4d)|*.c4g; *.c4p; *...
#define IDS_FILTER_BMP                   57385 // Windows Bitmap (.bmp)|*.bmp||
#define IDS_FILTER_C4S                   57386 // Clonk 4 Scenario (.c4s)|*.c4s||
#define IDS_FILTER_CLONKDAT              57387 // Clonk 3 Data (Clonk.dat)|Clonk.dat||
#define IDS_CHEAT_IDKFA                  57388 // IDKFA
#define IDS_BTN_PLAYERROSTER             57389 // <- Player &Roster
#define IDS_BTN_ROUNDOPTIONS             57390 // Round &Options ->
#define IDS_BTN_PREVROUNDSELECTION       57391 // <- Round &Selection
#define IDS_BTN_NEXTROUNDSELECTION       57392 // Round &Selection ->
#define IDS_HELP_WELCOME                 57393 // Welcome
#define IDS_IMPORT_NEWOBJECTS            57394 // Import new objects?
#define IDS_ERR_IMPORTOBJECTS            57395 // Object import error.
#define IDS_INVALID_CLONK                57396 // !!! Invalid Clonk !!!
#define IDS_DUMMYDLL                     57397 // (Dummy DLL)
#define IDS_INVALID_PLAYER               57398 // !!! Invalid Player!!!
#define IDS_INVALID_ROUND                57399 // !!! Invalid Round !!!
#define IDS_FILE_FRONTENDMID             57400 // Frontend.mid
#define IDS_MAP_DYNAMIC                  57401 // Dynamic landscape:
#define IDS_MAP_STATIC                   57402 // Static landscape:
#define IDS_MSG_RETIRECLONKS             57403 // Are you sure you want to retire all selected clonks?
#define IDS_MSG_DELETEFOLDER             57404 // Are you sure you want to delete this folder?
#define IDS_MSG_REMOVESTATICMAP          57405 // Are you sure you want to remove the static map?
#define IDS_MSG_DELETEPLAYER             57406 // Are you sure you want to delete this player?
#define IDS_MSG_DELETESCENARIO           57407 // Are you sure you want to delete this scenario?
#define IDS_MSG_ROUNDNOTSAVED            57408 // Round settings have not been saved.
#define IDS_MSG_SETTINGSALLPLAYERS       57409 // Are you sure you want to use these settings for all players?
#define IDS_MSG_NOERRORLOG               57410 // There was an error, but no error log was generated.
#define IDS_ERR_ADD                      57411 // Add failure
#define IDS_ERR_DELETE                   57412 // Delete failure
#define IDS_ERR_INVALIDGROUP             57413 // Invalid group file
#define IDS_ERR_RENAME                   57414 // Rename failure
#define IDS_ERR_RENAMENONAME             57415 // Zum Umbenennen erst im "als/zu:"-Eingabefeld einen neuen ...
#define IDS_ERR_IMPORTPLAYERS            57416 // There have been errors while trying to import tha player ...
#define IDS_MSG_OVERWRITEPLAYER          57417 // Overwrite player %s?
#define IDS_MSG_INVALIDPLAYERS           57418 // The following invalid players have not been loaded:\n
#define IDS_MSG_INVALIDROUNDS            57419 // The following invalid scenarios and folders have not been...
#define IDS_ERR_INVALIDMAPBMP            57420 // Make sure you use a valid landscape bitmap.
#define IDS_MSG_LOWCOLORDEPTH            57421 // You are using a low color depth setting for Windows.	he C...
#define IDS_MSG_MAXPLAYERS               57422 // Maximum number of players for this round is %i.
#define IDS_MSG_MELEEMINPLAYERS          57423 // At least two players need to participate in a melee round.
#define IDS_MSG_EXTENSIONUNREGISTERED    57424 // This scenario is part of a shareware extension pack that ...
#define IDS_ERR_NODEFS                   57425 // No object definitions available!
#define IDS_MSG_CANNOTDELETESCENARIO     57426 // This scenario cannot be deleted.
#define IDS_MSG_SCENARIOINFOLDER         57427 // This scenario is contained in a Clonk folder and cannot b...
#define IDS_ERR_NOMATERIALS              57428 // No material definitions available!
#define IDS_MSG_MISSIONACCESSDENIED      57429 // Mission access denied.
#define IDS_MSG_MINPLAYERSCOOP           57430 // At least one player needs to participate in a round.\nPle...
#define IDS_MSG_MINPLAYERSMELEE          57431 // At least two players need to participate in a melee round.
#define IDS_MSG_MINPLAYERSTEAMWORK       57432 // At least three players need to participate in a melee tea...
#define IDS_MSG_SAVEOUTSIDECLONKDIR      57433 // If you save the scenario in this directory it will not ap...
#define IDS_MSG_NOTIMPLEMENTED           57434 // Not yet implemented:\n
#define IDS_MSG_REGINVALID               57435 // The registration is are not valid.
#define IDS_MSG_REGTHANKS                57436 // Thank you for registering.
#define IDS_MSG_ADJUSTSTARTPOS           57437 // Don't forget to adjust player starting positions.
#define IDS_MSG_RESTOREDEFAULTKEYS       57438 // Are you sure you want to restore default keys?
#define IDS_MSG_RESTARTNEEDED            57439 // Some of your changes will have effect only after you rest...
#define IDS_MSG_EXTREGNEEDSREG           57440 // Extension packs can only be registered if the game is reg...
#define IDS_MSG_REGNEEDEDROUNDOPTIONS    57441 // You need to register before you can start a round from th...
#define IDS_MSG_REGNEEDEDSAVE            57442 // You need to register before you can save a modified scena...
#define IDS_MSG_REGISTEREDONLY           57443 // This scenario can be played with the registered version o...
#define IDS_FILE_MUSICGROUP              57444 // Music.c4g
#define IDS_NEVERSHOWN                   57445 // Garantiert nicht im Spiel erscheinender String (!!!!!)
#define IDS_MUTEX_NAME                   57446 // Clonk4FE_OneInstanceOnly_Mutex
#define IDS_COLUMN_NAME                  57447 // Name
#define IDS_NEWBIE                       57448 // Newbie
#define IDS_NEWPLAYER_COMMENT            57449 // I'm the new guy.
#define IDS_NEWPLAYER_NAME               57450 // New player
#define IDS_OPTIONS                      57451 // Options
#define IDS_GAMEPAD                      57452 // Game pad
#define IDS_PLAYER                       57453 // Player
#define IDS_TAB_PLAYERS                  57454 // Players
#define IDS_PLAYERROSTER                 57455 // Player roster
#define IDS_PLAYERPROPERTIES             57456 // Player properties
#define IDS_COLUMN_PLAYINGTIME           57457 // Playing time
#define IDS_MSG_PROMOTED                 57458 // %s is promoted to %s. Congratulations!
#define IDS_BTN_QUIT                     57459 // &Quit
#define IDS_COLUMN_RANK                  57460 // Rank
#define IDS_FILE_RICHEDDLL               57461 // RichEd32.dll
#define IDS_REGISTRY_KEY                 57462 // RedWolf Design
#define IDS_SECTION_CONTROLS             57463 // Controls
#define IDS_SECTION_GENERAL              57464 // General
#define IDS_SECTION_GRAPHICS             57465 // Graphics
#define IDS_ENTRY_PARTICIPANT            57466 // Participant%i
#define IDS_SECTION_PLAYERCREWPAGE       57467 // PlayerCrewPage
#define IDS_SECTION_PLAYERPAGE           57468 // PlayerPage
#define IDS_ENTRY_KBDKEY                 57469 // Kbd%iKey%i
#define IDS_ENTRY_PADKEY                 57470 // Pad%iKey%i
#define IDS_SECTION_ROUNDPAGE            57471 // RoundPage
#define IDS_SECTION_SHOWDLGS             57472 // ShowDlgs
#define IDS_SECTION_SOUND                57473 // Sound
#define IDS_ROUNDOPTIONS                 57474 // Round options
#define IDS_TAB_ROUNDS                   57475 // Rounds
#define IDS_ROUNDSELECTION               57476 // Round selection
#define IDS_COLUMN_LOST                  57477 // Lost
#define IDS_COLUMN_WON                   57478 // Won
#define IDS_COLUMN_SCORE                 57479 // Score
#define IDS_SHOWDLG_RETIRECLONKS         57480 // Confirm clonk retirement
#define IDS_SHOWDLG_DELETEFOLDER         57481 // Confirm folder deletion
#define IDS_SHOWDLG_DELETEPLAYER         57482 // Confirm player deletion
#define IDS_SHOWDLG_DELETEROUND          57483 // Confirm round deletion
#define IDS_SHOWDLG_SETTINGSALLPLAYERS   57485 // Confirm player start settings override
#define IDS_SHOWDLG_INTRO                57486 // Splash dialog
#define IDS_SHOWDLG_LOWCOLORDEPTH        57487 // Low color depth warning
#define IDS_INTRO                        57488 // Intro
#define IDS_DEFAULT_FEFONT               57489 // MS Sans Serif
#define IDS_DEFAULT_RXFONT               57490 // MS Sans Serif
#define IDS_FILE_MUSICTMP                57491 // ~Music.tmp
#define IDS_TIMEFORMAT                   57492 // %M:%S
#define IDS_UNREGISTERED_SCRAMBLED       57493 // 2_QcWGR\^OUVV)
#define IDS_COLUMN_VALUE                 57494 // Value
#define IDS_MASTERCODE                   57495 // MasterCode: 4472982458
#define IDS_FILE_WRITETEST               57496 // ~WriteTest.tmp
#define IDS_URL_REDWOLF                  57497 // http://www.redwolf.de
#define IDS_MSG_PROMODE                  57498 // The professional mode is designed for advanced players on...
#define IDS_BTN_DUNNO                    57499 // Dunno
#define IDS_BTN_MAYBE                    57500 // Maybe
#define IDS_MSG_CDNOPLAYERS              57501 // If you run Clonk from CD, no players can be created or ed...
#define IDS_MSG_CDNOSAVE                 57502 // If you run Clonk from CD, no scenarios can be saved.
#define IDS_TAB_PRO                      57503 // Pro
#define IDS_IDLIST_CREATEOBJECTS         57504 // Create objects
#define IDS_IDLIST_REMOVEOBJECTS         57505 // Remove objects
#define IDS_HELP_EXTENSIONPACKS          57506 // Extension packs
#define IDS_FILTER_RTF                   57507 // Rich Text Format (.rtf)|*.rtf||
#define IDS_FILE_DESCDE                  57508 // DescDE.rtf
#define IDS_FILE_TITLEBMP                57509 // Title.bmp
#define IDS_FILE_SKYBMP                  57510 // Sky.bmp
#define IDS_FILE_TITLETXT                57511 // Title.txt
#define IDS_FILE_DESCRTF                 57512 // Desc*.rtf
#define IDS_FILE_PORTRAIT                57513 // Portrait.bmp
#define IDS_FILE_SCRIPT                  57514 // C4Script.c
#define IDS_CLONK_TYPEEXPERIENCE         57515 // Type: %s, Experience: %d
#define IDS_CLONK_PROMOTIONAT            57516 // Promotion to %s at %d.
#define IDS_CLONK_NOPROMOTION            57517 // No further promotion.
#define IDS_CLONK_NODUTY                 57518 // unknown (no duty)
#define IDS_SCRAMBLED_UNUSED             57519 // Rs#lnk$
#define IDS_FILE_HELP                    57520 // Clonk4.hlp
#define IDS_SHOWDLG_SPLASH               57521 // Splash screen
#define IDS_FILTER_SCRIPT                57522 // C4Script (.c)|*.c||
#define IDS_MSG_DOWNGRADE                57523 // Downgrading is uncool.
#define IDS_VERSION_FRONTEND             57524 // Frontend version
#define IDS_VERSION_ENGINE               57525 // Engine version
#define IDS_BUGFREE                      57526 // "100% bug free!" © RedWolf Design
