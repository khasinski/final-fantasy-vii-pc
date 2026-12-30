#ifndef MAGIC_FILES_H
#define MAGIC_FILES_H

#include "magic/magic.h"

// MAGIC/*.BIN, in the order of g_BattleMagicFiles
enum MagicFile {
    MAGIC_FILE_CAREL,
    MAGIC_FILE_FIRE,
    MAGIC_FILE_FAIRA,
    MAGIC_FILE_THUNDER,
    MAGIC_FILE_THUNDERA,
    MAGIC_FILE_THUNDG1,
    MAGIC_FILE_THUNDG2,
    MAGIC_FILE_BRIZAD,
    MAGIC_FILE_BRIZARA,
    MAGIC_FILE_GRAVIDE,
    MAGIC_FILE_SLOW,
    MAGIC_FILE_BARRIER,
    MAGIC_FILE_MABARIA,
    MAGIC_FILE_REFREC,
    MAGIC_FILE_BERSERK,
    MAGIC_FILE_RIVA,
    MAGIC_FILE_THREAT,
    MAGIC_FILE_IYASHI,
    MAGIC_FILE_BLAVER,
    MAGIC_FILE_KYOGIRI,
    MAGIC_FILE_HVSHOT,
    MAGIC_FILE_LASER,
    MAGIC_FILE_DEJON,
    MAGIC_FILE_TORNADO,
    MAGIC_FILE_GRAVIRA,
    MAGIC_FILE_GRAVIGA1,
    MAGIC_FILE_GRAVIGA2,
    MAGIC_FILE_COMET,
    MAGIC_FILE_BIO,
    MAGIC_FILE_BIORA,
    MAGIC_FILE_COMETEO,
    MAGIC_FILE_BIOGA1,
    MAGIC_FILE_BIOGA2,
    MAGIC_FILE_BREAK,
    MAGIC_FILE_ESCAPE,
    MAGIC_FILE_ESNA,
    MAGIC_FILE_RESIST,
    MAGIC_FILE_W_WIND,
    MAGIC_FILE_ELEVATOR,
    MAGIC_FILE_TITAN,
    MAGIC_FILE_LAMU,
    MAGIC_FILE_IFLEET,
    MAGIC_FILE_SIVA,
    MAGIC_FILE_FREEZE,
    MAGIC_FILE_FLAME,
    MAGIC_FILE_ALMIGHTY,
    MAGIC_FILE_WHIRL,
    MAGIC_FILE_TEARS,
    MAGIC_FILE_TIMEDMG,
    MAGIC_FILE_SLIPL,
    MAGIC_FILE_HEIST,
    MAGIC_FILE_QUEIR,
    MAGIC_FILE_QUEIG,
    MAGIC_FILE_QUEIK,
    MAGIC_FILE_SAILESS,
    MAGIC_FILE_STOP,
    MAGIC_FILE_FLEA,
    MAGIC_FILE_FAIGA,
    MAGIC_FILE_BRIZAG,
    MAGIC_FILE_BEATA,
    MAGIC_FILE_ALTEMA,
    MAGIC_FILE_DEBARIA,
    MAGIC_FILE_SFLEA,
    MAGIC_FILE_DETHPER,
    MAGIC_FILE_MINIMAM,
    MAGIC_FILE_TODO,
    MAGIC_FILE_TRAINN,
    MAGIC_FILE_MAGIKAL,
    MAGIC_FILE_AQUA,
    MAGIC_FILE_GOBLINP,
    MAGIC_FILE_HATENA,
    MAGIC_FILE_KUSAI,
    MAGIC_FILE_HANMMER,
    MAGIC_FILE_DRAGONN,
    MAGIC_FILE_KAERU,
    MAGIC_FILE_DETHFO,
    MAGIC_FILE_LV5DETH,
    MAGIC_FILE_FAIGA2,
    MAGIC_FILE_REAZER,
    MAGIC_FILE_MATRA,
    MAGIC_FILE_LV4JIBAK,
    MAGIC_FILE_MYTYG,
    MAGIC_FILE_NANNTOKA,
    MAGIC_FILE_SENNKOKU,
    MAGIC_FILE_RAISE,
    MAGIC_FILE_DEATH,
    MAGIC_FILE_CONF,
    MAGIC_FILE_ONPA,
    MAGIC_FILE_BACUME,
    MAGIC_FILE_SEARCH,
    MAGIC_FILE_HARI1000,
    MAGIC_FILE_SEED,
    MAGIC_FILE_MGBEAM,
    MAGIC_FILE_TAN,
    MAGIC_FILE_KIEN,
    MAGIC_FILE_KONOHA,
    MAGIC_FILE_SUNA,
    MAGIC_FILE_ITO,
    MAGIC_FILE_HIKARI,
    MAGIC_FILE_LASER2,
    MAGIC_FILE_YU_WAKU,
    MAGIC_FILE_BLASTER,
    MAGIC_FILE_MISSILE,
    MAGIC_FILE_KAMA,
    MAGIC_FILE_Q_KETSU,
    MAGIC_FILE_SUMI,
    MAGIC_FILE_KAMA2,
    MAGIC_FILE_JIBAKU1,
    MAGIC_FILE_Q_SHU,
    MAGIC_FILE_OSEN,
    MAGIC_FILE_TRIANGLE,
    MAGIC_FILE_MIZU,
    MAGIC_FILE_HARRIER,
    MAGIC_FILE_RAKUSEKI,
    MAGIC_FILE_CBREATH,
    MAGIC_FILE_ATOMIC,
    MAGIC_FILE_NONOSHI,
    MAGIC_FILE_OIL,
    MAGIC_FILE_DOKUFUKI,
    MAGIC_FILE_DOKUEKI,
    MAGIC_FILE_FUBUKI,
    MAGIC_FILE_QUASAR,
    MAGIC_FILE_SOUTHERN,
    MAGIC_FILE_NORTHERN,
    MAGIC_FILE_SCOPE,
    MAGIC_FILE_TOBOE,
    MAGIC_FILE_KAFUN,
    MAGIC_FILE_OTSUNAMI,
    MAGIC_FILE_SMOG2,
    MAGIC_FILE_KINZAN,
    MAGIC_FILE_CHIKASUI,
    MAGIC_FILE_AWA,
    MAGIC_FILE_THUNDER2,
    MAGIC_FILE_ONSEN,
    MAGIC_FILE_MAGMA,
    MAGIC_FILE_NETSU,
    MAGIC_FILE_GEKI1,
    MAGIC_FILE_GEKI2,
    MAGIC_FILE_AEROGA,
    MAGIC_FILE_HAKAI,
    MAGIC_FILE_WLASER,
    MAGIC_FILE_TSURARA,
    MAGIC_FILE_JIBAKU2,
    MAGIC_FILE_KAEN,
    MAGIC_FILE_KAEN2,
    MAGIC_FILE_REIKI,
    MAGIC_FILE_HIKARI2,
    MAGIC_FILE_HIKARI3,
    MAGIC_FILE_MAGMA2,
    MAGIC_FILE_SEALD,
    MAGIC_FILE_HEATBU,
    MAGIC_FILE_AYASII,
    MAGIC_FILE_DAISENP,
    MAGIC_FILE_UTAGOE,
    MAGIC_FILE_ZENBAKU,
    MAGIC_FILE_RENBAKU,
    MAGIC_FILE_YAMI,
    MAGIC_FILE_REITO,
    MAGIC_FILE_KOUDAN1,
    MAGIC_FILE_KOUDAN2,
    MAGIC_FILE_ROCKET,
    MAGIC_FILE_NADARE,
    MAGIC_FILE_ELECBALL,
    MAGIC_FILE_TAIL,
    MAGIC_FILE_JIBASIRI,
    MAGIC_FILE_SHOWER,
    MAGIC_FILE_GAS,
    MAGIC_FILE_HAKUGEK1,
    MAGIC_FILE_HAKUGEK2,
    MAGIC_FILE_JAMMER,
    MAGIC_FILE_JAMMER2,
    MAGIC_FILE_PINK,
    MAGIC_FILE_KONA,
    MAGIC_FILE_NAPALM,
    MAGIC_FILE_SEKIKA,
    MAGIC_FILE_RMISSILE,
    MAGIC_FILE_DAIONPA,
    MAGIC_FILE_FROG,
    MAGIC_FILE_KOROSI,
    MAGIC_FILE_PHOENIX,
    MAGIC_FILE_VEGET,
    MAGIC_FILE_MIZUFUKI,
    MAGIC_FILE_GESUI,
    MAGIC_FILE_TBREATH,
    MAGIC_FILE_HO_DEN,
    MAGIC_FILE_SAIKYO,
    MAGIC_FILE_KAKUSAN,
    MAGIC_FILE_ENERGY,
    MAGIC_FILE_HADO,
    MAGIC_FILE_CHOCO0,
    MAGIC_FILE_DEBUCHO,
    MAGIC_FILE_ALEX,
    MAGIC_FILE_ALEX1,
    MAGIC_FILE_KUJATA,
    MAGIC_FILE_KUJATA1,
    MAGIC_FILE_SPADE1,
    MAGIC_FILE_SPADE2,
    MAGIC_FILE_HEART1,
    MAGIC_FILE_HEART2,
    MAGIC_FILE_CLUB1,
    MAGIC_FILE_CLUB2,
    MAGIC_FILE_DIA1,
    MAGIC_FILE_DIA2,
    MAGIC_FILE_JOKER1,
    MAGIC_FILE_JOKER2,
    MAGIC_FILE_SLDFANG,
    MAGIC_FILE_TIFA,
    MAGIC_FILE_TIFATIFA,
    MAGIC_FILE_SHIELD,
    MAGIC_FILE_HADOHO,
    MAGIC_FILE_RE_DO,
    MAGIC_FILE_SHAKU,
    MAGIC_FILE_CHO_KYU,
    MAGIC_FILE_TUPON,
    MAGIC_FILE_TUPON1,
    MAGIC_FILE_FULLCARE,
    MAGIC_FILE_ROLLFIRE,
    MAGIC_FILE_WPCU,
    MAGIC_FILE_WPBA,
    MAGIC_FILE_WPEA,
    MAGIC_FILE_WPSI,
    MAGIC_FILE_WPYU,
    MAGIC_FILE_WPKE,
    MAGIC_FILE_WPBI,
    MAGIC_FILE_TOYBOX,
    MAGIC_FILE_HMOON,
    MAGIC_FILE_SDUST,
    MAGIC_FILE_LUNATIC,
    MAGIC_FILE_ERAVE,
    MAGIC_FILE_COSMO,
    MAGIC_FILE_MDANCE,
    MAGIC_FILE_TSOL,
    MAGIC_FILE_LGIRL,
    MAGIC_FILE_MRAIN,
    MAGIC_FILE_GARYU,
    MAGIC_FILE_HADES,
    MAGIC_FILE_DYNAMITE,
    MAGIC_FILE_MEIKYO,
    MAGIC_FILE_HIWIND,
    MAGIC_FILE_SHINRA,
    MAGIC_FILE_BOOST,
    MAGIC_FILE_MOD,
    MAGIC_FILE_HYPER,
    MAGIC_FILE_DIVE,
    MAGIC_FILE_RANTO,
    MAGIC_FILE_JINRAI,
    MAGIC_FILE_CHI,
    MAGIC_FILE_GAISHU,
    MAGIC_FILE_SEIJA,
    MAGIC_FILE_M_BREAK,
    MAGIC_FILE_BEAT,
    MAGIC_FILE_BEAST,
    MAGIC_FILE_ODIN2,
    MAGIC_FILE_ODIN1,
    MAGIC_FILE_DISE,
    MAGIC_FILE_BRIZAG2,
    MAGIC_FILE_ODIN1_LZS,
    MAGIC_FILE_VAHAMUT,
    MAGIC_FILE_VAHAMUT1,
    MAGIC_FILE_BRAND,
    MAGIC_FILE_GAISEI,
    MAGIC_FILE_GATTAI,
    MAGIC_FILE_VAHAMUT2,
    MAGIC_FILE_VAHA2_1,
    MAGIC_FILE_VAHA2_2,
    MAGIC_FILE_VAHAMUT0,
    MAGIC_FILE_VAHA0_1,
    MAGIC_FILE_VAHA0_2,
    MAGIC_FILE_VAHA0_3,
    MAGIC_FILE_VAHA0_4,
    MAGIC_FILE_VAHA0_5,
    MAGIC_FILE_KNIGHTS,
    MAGIC_FILE_KNIGHT1,
    MAGIC_FILE_KNIGHT2,
    MAGIC_FILE_KNIGHT3,
    MAGIC_FILE_KNIGHT4,
    MAGIC_FILE_KNIGHT5,
    MAGIC_FILE_KNIGHT6,
    MAGIC_FILE_KNIGHT7,
    MAGIC_FILE_KNIGHT8,
    MAGIC_FILE_KNIGHT9,
    MAGIC_FILE_KNIGHT10,
    MAGIC_FILE_KNIGHT11,
    MAGIC_FILE_KNIGHT12,
    MAGIC_FILE_KNIGHT13,
    MAGIC_FILE_KNIGHT14,
    MAGIC_FILE_KNIGHT15,
    MAGIC_FILE_GOSPEL,
    MAGIC_FILE_JAKI,
    MAGIC_FILE_GRENADE,
    MAGIC_FILE_S_BEAM,
    MAGIC_FILE_HAKOU,
    MAGIC_FILE_BUSHIN2,
    MAGIC_FILE_LASBOSS2,
    MAGIC_FILE_LASTBOSS,
    MAGIC_FILE_CATASTRO,
    MAGIC_FILE_H_BLOW,
    MAGIC_FILE_CLIMB,
    MAGIC_FILE_ANGERMAX,
    MAGIC_FILE_ECHOES,
    MAGIC_FILE_SMKBALL,
    MAGIC_FILE_SPARK,
    MAGIC_FILE_NIGHT,
    MAGIC_FILE_SATAN,
    MAGIC_FILE_PUNCH,
    MAGIC_FILE_DAICHI,
    MAGIC_FILE_S_GUARD,
    MAGIC_FILE_LASBOSS,
    MAGIC_FILE_WALL,
    MAGIC_FILE_MAGEND,
    MAGIC_FILE_TO_SEKI,
    MAGIC_FILE_DEADSEF,
#if defined(RETAIL) || defined(BATTLE_POST_JP)
    MAGIC_FILE_ANTLION,
    MAGIC_FILE_STING,
    MAGIC_FILE_WEP3,
    MAGIC_FILE_BEAM,
    MAGIC_FILE_WEP4,
    MAGIC_FILE_DIA,
    MAGIC_FILE_LAST_DISC, // the effect of Sephiroth that only the last disc has
#endif
};

// Where the effects start. A name with a number is another entry point of the same file
void* MAGIC_Aeroga(s32 targetMask, s32 callbackArg);
void* MAGIC_Almighty(s32 targetMask, s32 callbackArg);
void* MAGIC_Altema(s32 targetMask, s32 callbackArg);
void* MAGIC_Angermax(s32 targetMask, s32 callbackArg);
void* MAGIC_Aqua(s32 targetMask, s32 callbackArg);
void* MAGIC_Atomic(s32 targetMask, s32 callbackArg);
void* MAGIC_Awa(s32 targetMask, s32 callbackArg);
void* MAGIC_Ayasii(s32 targetMask, s32 callbackArg);
void* MAGIC_Bacume(s32 targetMask, s32 callbackArg);
void* MAGIC_Beast(s32 targetMask, s32 callbackArg);
void* MAGIC_Beat(s32 targetMask, s32 callbackArg);
void* MAGIC_Beata(s32 targetMask, s32 callbackArg);
void* MAGIC_Berserk(s32 targetMask, s32 callbackArg);
void* MAGIC_Bio(s32 targetMask, s32 callbackArg);
void* MAGIC_Bioga1(s32 targetMask, s32 callbackArg);
void* MAGIC_Biora(s32 targetMask, s32 callbackArg);
void* MAGIC_Blaster(s32 targetMask, s32 callbackArg);
void* MAGIC_Blaver(s32 targetMask, s32 callbackArg);
void* MAGIC_Boost(s32 targetMask, s32 callbackArg);
void* MAGIC_Brand(s32 targetMask, s32 callbackArg);
void* MAGIC_Break(s32 targetMask, s32 callbackArg);
void* MAGIC_Brizag(s32 targetMask, s32 callbackArg);
void* MAGIC_Brizag2(s32 targetMask, s32 callbackArg);
void* MAGIC_Bushin2(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_10(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_11(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_12(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_7(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_8(s32 targetMask, s32 callbackArg);
void* MAGIC_Carel_9(s32 targetMask, s32 callbackArg);
void* MAGIC_Catastro(s32 targetMask, s32 callbackArg);
void* MAGIC_Cbreath(s32 targetMask, s32 callbackArg);
void* MAGIC_Chi(s32 targetMask, s32 callbackArg);
void* MAGIC_Chikasui(s32 targetMask, s32 callbackArg);
void* MAGIC_ChoKyu(s32 targetMask, s32 callbackArg);
void* MAGIC_Climb(s32 targetMask, s32 callbackArg);
void* MAGIC_Club1(s32 targetMask, s32 callbackArg);
void* MAGIC_Club2(s32 targetMask, s32 callbackArg);
void* MAGIC_Comet(s32 targetMask, s32 callbackArg);
void* MAGIC_Cometeo(s32 targetMask, s32 callbackArg);
void* MAGIC_Cosmo(s32 targetMask, s32 callbackArg);
void* MAGIC_Daichi(s32 targetMask, s32 callbackArg);
void* MAGIC_Daionpa(s32 targetMask, s32 callbackArg);
void* MAGIC_Daisenp(s32 targetMask, s32 callbackArg);
void* MAGIC_Daisenp_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Debaria(s32 targetMask, s32 callbackArg);
void* MAGIC_Dejon(s32 targetMask, s32 callbackArg);
void* MAGIC_Dethfo(s32 targetMask, s32 callbackArg);
void* MAGIC_Dethper(s32 targetMask, s32 callbackArg);
void* MAGIC_Dia1(s32 targetMask, s32 callbackArg);
void* MAGIC_Dia2(s32 targetMask, s32 callbackArg);
void* MAGIC_Dise(s32 targetMask, s32 callbackArg);
void* MAGIC_Dive(s32 targetMask, s32 callbackArg);
void* MAGIC_Dokueki(s32 targetMask, s32 callbackArg);
void* MAGIC_Dokufuki(s32 targetMask, s32 callbackArg);
void* MAGIC_Dokufuki_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Dragonn(s32 targetMask, s32 callbackArg);
void* MAGIC_Dynamite(s32 targetMask, s32 callbackArg);
void* MAGIC_Echoes(s32 targetMask, s32 callbackArg);
void* MAGIC_Elecball(s32 targetMask, s32 callbackArg);
void* MAGIC_Elevator(s32 targetMask, s32 callbackArg);
void* MAGIC_Energy(s32 targetMask, s32 callbackArg);
void* MAGIC_Erave(s32 targetMask, s32 callbackArg);
void* MAGIC_Escape(s32 targetMask, s32 callbackArg);
void* MAGIC_Esna(s32 targetMask, s32 callbackArg);
void* MAGIC_Faiga(s32 targetMask, s32 callbackArg);
void* MAGIC_Fire_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Flame(s32 targetMask, s32 callbackArg);
void* MAGIC_Flame_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Flame_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Flame_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Flame_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Flame_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Flea(s32 targetMask, s32 callbackArg);
void* MAGIC_Freeze(s32 targetMask, s32 callbackArg);
void* MAGIC_Frog(s32 targetMask, s32 callbackArg);
void* MAGIC_Fubuki(s32 targetMask, s32 callbackArg);
void* MAGIC_Fullcare(s32 targetMask, s32 callbackArg);
void* MAGIC_Gaisei(s32 targetMask, s32 callbackArg);
void* MAGIC_Gaishu(s32 targetMask, s32 callbackArg);
void* MAGIC_Garyu(s32 targetMask, s32 callbackArg);
void* MAGIC_Garyu_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Gas(s32 targetMask, s32 callbackArg);
void* MAGIC_Gattai(s32 targetMask, s32 callbackArg);
void* MAGIC_Geki1(s32 targetMask, s32 callbackArg);
void* MAGIC_Geki2(s32 targetMask, s32 callbackArg);
void* MAGIC_Gesui(s32 targetMask, s32 callbackArg);
void* MAGIC_Gesui_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Goblinp(s32 targetMask, s32 callbackArg);
void* MAGIC_Gospel(s32 targetMask, s32 callbackArg);
void* MAGIC_Gravide(s32 targetMask, s32 callbackArg);
void* MAGIC_Graviga1(s32 targetMask, s32 callbackArg);
void* MAGIC_Gravira(s32 targetMask, s32 callbackArg);
void* MAGIC_Grenade(s32 targetMask, s32 callbackArg);
void* MAGIC_HBlow(s32 targetMask, s32 callbackArg);
void* MAGIC_Hado(s32 targetMask, s32 callbackArg);
void* MAGIC_Hadoho(s32 targetMask, s32 callbackArg);
void* MAGIC_Hakai(s32 targetMask, s32 callbackArg);
void* MAGIC_Hakou(s32 targetMask, s32 callbackArg);
void* MAGIC_Hakou_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Hakugek1(s32 targetMask, s32 callbackArg);
void* MAGIC_Hakugek2(s32 targetMask, s32 callbackArg);
void* MAGIC_Hanmmer(s32 targetMask, s32 callbackArg);
void* MAGIC_Hari1000(s32 targetMask, s32 callbackArg);
void* MAGIC_Harrier(s32 targetMask, s32 callbackArg);
void* MAGIC_Hatena(s32 targetMask, s32 callbackArg);
void* MAGIC_Heart1(s32 targetMask, s32 callbackArg);
void* MAGIC_Heart2(s32 targetMask, s32 callbackArg);
void* MAGIC_Heatbu(s32 targetMask, s32 callbackArg);
void* MAGIC_Heist(s32 targetMask, s32 callbackArg);
void* MAGIC_Hikari(s32 targetMask, s32 callbackArg);
void* MAGIC_Hikari2(s32 targetMask, s32 callbackArg);
void* MAGIC_Hikari3(s32 targetMask, s32 callbackArg);
void* MAGIC_Hiwind(s32 targetMask, s32 callbackArg);
void* MAGIC_Hmoon(s32 targetMask, s32 callbackArg);
void* MAGIC_HoDen(s32 targetMask, s32 callbackArg);
void* MAGIC_Hvshot(s32 targetMask, s32 callbackArg);
void* MAGIC_Hyper(s32 targetMask, s32 callbackArg);
void* MAGIC_Ito(s32 targetMask, s32 callbackArg);
void* MAGIC_Iyashi(s32 targetMask, s32 callbackArg);
void* MAGIC_Jaki(s32 targetMask, s32 callbackArg);
void* MAGIC_Jammer(s32 targetMask, s32 callbackArg);
void* MAGIC_Jammer2(s32 targetMask, s32 callbackArg);
void* MAGIC_Jibaku1(s32 targetMask, s32 callbackArg);
void* MAGIC_Jibaku2(s32 targetMask, s32 callbackArg);
void* MAGIC_Jibasiri(s32 targetMask, s32 callbackArg);
void* MAGIC_Jinrai(s32 targetMask, s32 callbackArg);
void* MAGIC_Joker2(s32 targetMask, s32 callbackArg);
void* MAGIC_Kaen(s32 targetMask, s32 callbackArg);
void* MAGIC_Kaen2(s32 targetMask, s32 callbackArg);
void* MAGIC_Kaeru(s32 targetMask, s32 callbackArg);
void* MAGIC_Kafun(s32 targetMask, s32 callbackArg);
void* MAGIC_Kafun_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Kakusan(s32 targetMask, s32 callbackArg);
void* MAGIC_Kama(s32 targetMask, s32 callbackArg);
void* MAGIC_Kama2(s32 targetMask, s32 callbackArg);
void* MAGIC_Kien(s32 targetMask, s32 callbackArg);
void* MAGIC_Kinzan(s32 targetMask, s32 callbackArg);
void* MAGIC_Kona(s32 targetMask, s32 callbackArg);
void* MAGIC_Konoha(s32 targetMask, s32 callbackArg);
void* MAGIC_Korosi(s32 targetMask, s32 callbackArg);
void* MAGIC_Koudan1(s32 targetMask, s32 callbackArg);
void* MAGIC_Koudan2(s32 targetMask, s32 callbackArg);
void* MAGIC_Kusai(s32 targetMask, s32 callbackArg);
void* MAGIC_Kyogiri(s32 targetMask, s32 callbackArg);
void* MAGIC_Lasboss(s32 targetMask, s32 callbackArg);
void* MAGIC_Lasboss2(s32 targetMask, s32 callbackArg);
void* MAGIC_Laser(s32 targetMask, s32 callbackArg);
void* MAGIC_Laser2(s32 targetMask, s32 callbackArg);
void* MAGIC_Lgirl(s32 targetMask, s32 callbackArg);
void* MAGIC_Lunatic(s32 targetMask, s32 callbackArg);
void* MAGIC_Lv4Jibak(s32 targetMask, s32 callbackArg);
void* MAGIC_MBreak(s32 targetMask, s32 callbackArg);
void* MAGIC_Magend(s32 targetMask, s32 callbackArg);
void* MAGIC_Magikal(s32 targetMask, s32 callbackArg);
void* MAGIC_Magma(s32 targetMask, s32 callbackArg);
void* MAGIC_Magma2(s32 targetMask, s32 callbackArg);
void* MAGIC_Matra(s32 targetMask, s32 callbackArg);
void* MAGIC_Meikyo(s32 targetMask, s32 callbackArg);
void* MAGIC_Mgbeam(s32 targetMask, s32 callbackArg);
void* MAGIC_Minimam(s32 targetMask, s32 callbackArg);
void* MAGIC_Missile(s32 targetMask, s32 callbackArg);
void* MAGIC_Mizu(s32 targetMask, s32 callbackArg);
void* MAGIC_Mizufuki(s32 targetMask, s32 callbackArg);
void* MAGIC_Mod(s32 targetMask, s32 callbackArg);
void* MAGIC_Mrain(s32 targetMask, s32 callbackArg);
void* MAGIC_Mytyg(s32 targetMask, s32 callbackArg);
void* MAGIC_Nadare(s32 targetMask, s32 callbackArg);
void* MAGIC_Nanntoka(s32 targetMask, s32 callbackArg);
void* MAGIC_Napalm(s32 targetMask, s32 callbackArg);
void* MAGIC_Netsu(s32 targetMask, s32 callbackArg);
void* MAGIC_Night(s32 targetMask, s32 callbackArg);
void* MAGIC_Nonoshi(s32 targetMask, s32 callbackArg);
void* MAGIC_Northern(s32 targetMask, s32 callbackArg);
void* MAGIC_Oil(s32 targetMask, s32 callbackArg);
void* MAGIC_Onpa(s32 targetMask, s32 callbackArg);
void* MAGIC_Onsen(s32 targetMask, s32 callbackArg);
void* MAGIC_Osen(s32 targetMask, s32 callbackArg);
void* MAGIC_Otsunami(s32 targetMask, s32 callbackArg);
void* MAGIC_Pink(s32 targetMask, s32 callbackArg);
void* MAGIC_Punch(s32 targetMask, s32 callbackArg);
void* MAGIC_Punch_2(s32 targetMask, s32 callbackArg);
void* MAGIC_QKetsu(s32 targetMask, s32 callbackArg);
void* MAGIC_QShu(s32 targetMask, s32 callbackArg);
void* MAGIC_Quasar(s32 targetMask, s32 callbackArg);
void* MAGIC_Queig(s32 targetMask, s32 callbackArg);
void* MAGIC_Queik(s32 targetMask, s32 callbackArg);
void* MAGIC_Queir(s32 targetMask, s32 callbackArg);
void* MAGIC_Rakuseki(s32 targetMask, s32 callbackArg);
void* MAGIC_Ranto(s32 targetMask, s32 callbackArg);
void* MAGIC_ReDo(s32 targetMask, s32 callbackArg);
void* MAGIC_Reazer(s32 targetMask, s32 callbackArg);
void* MAGIC_Reiki(s32 targetMask, s32 callbackArg);
void* MAGIC_Reito(s32 targetMask, s32 callbackArg);
void* MAGIC_Renbaku(s32 targetMask, s32 callbackArg);
void* MAGIC_Resist(s32 targetMask, s32 callbackArg);
void* MAGIC_Rmissile(s32 targetMask, s32 callbackArg);
void* MAGIC_Rocket(s32 targetMask, s32 callbackArg);
void* MAGIC_Rollfire(s32 targetMask, s32 callbackArg);
void* MAGIC_SBeam(s32 targetMask, s32 callbackArg);
void* MAGIC_SGuard(s32 targetMask, s32 callbackArg);
void* MAGIC_Saikyo(s32 targetMask, s32 callbackArg);
void* MAGIC_Sailess(s32 targetMask, s32 callbackArg);
void* MAGIC_Satan(s32 targetMask, s32 callbackArg);
void* MAGIC_Satan_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Scope(s32 targetMask, s32 callbackArg);
void* MAGIC_Sdust(s32 targetMask, s32 callbackArg);
void* MAGIC_Seald(s32 targetMask, s32 callbackArg);
void* MAGIC_Search(s32 targetMask, s32 callbackArg);
void* MAGIC_Seed(s32 targetMask, s32 callbackArg);
void* MAGIC_Seija(s32 targetMask, s32 callbackArg);
void* MAGIC_Sekika(s32 targetMask, s32 callbackArg);
void* MAGIC_Sflea(s32 targetMask, s32 callbackArg);
void* MAGIC_Shaku(s32 targetMask, s32 callbackArg);
void* MAGIC_Shield(s32 targetMask, s32 callbackArg);
void* MAGIC_Shield_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Shinra(s32 targetMask, s32 callbackArg);
void* MAGIC_Shower(s32 targetMask, s32 callbackArg);
void* MAGIC_Sldfang(s32 targetMask, s32 callbackArg);
void* MAGIC_Sldfang_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Slipl(s32 targetMask, s32 callbackArg);
void* MAGIC_Slow(s32 targetMask, s32 callbackArg);
void* MAGIC_Smkball(s32 targetMask, s32 callbackArg);
void* MAGIC_Smog2(s32 targetMask, s32 callbackArg);
void* MAGIC_Southern(s32 targetMask, s32 callbackArg);
void* MAGIC_Spade1(s32 targetMask, s32 callbackArg);
void* MAGIC_Spade2(s32 targetMask, s32 callbackArg);
void* MAGIC_Spark(s32 targetMask, s32 callbackArg);
void* MAGIC_Stop(s32 targetMask, s32 callbackArg);
void* MAGIC_Sumi(s32 targetMask, s32 callbackArg);
void* MAGIC_Suna(s32 targetMask, s32 callbackArg);
void* MAGIC_Tail(s32 targetMask, s32 callbackArg);
void* MAGIC_Tan(s32 targetMask, s32 callbackArg);
void* MAGIC_Tbreath(s32 targetMask, s32 callbackArg);
void* MAGIC_Tears(s32 targetMask, s32 callbackArg);
void* MAGIC_Threat(s32 targetMask, s32 callbackArg);
void* MAGIC_Thunder2(s32 targetMask, s32 callbackArg);
void* MAGIC_Thundg1(s32 targetMask, s32 callbackArg);
void* MAGIC_Thundg2(s32 targetMask, s32 callbackArg);
void* MAGIC_Tifa(s32 targetMask, s32 callbackArg);
void* MAGIC_Tifa_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Timedmg(s32 targetMask, s32 callbackArg);
void* MAGIC_ToSeki(s32 targetMask, s32 callbackArg);
void* MAGIC_Toboe(s32 targetMask, s32 callbackArg);
void* MAGIC_Todo(s32 targetMask, s32 callbackArg);
void* MAGIC_Tornado(s32 targetMask, s32 callbackArg);
void* MAGIC_Toybox(s32 targetMask, s32 callbackArg);
void* MAGIC_Toybox_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Toybox_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Toybox_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Trainn(s32 targetMask, s32 callbackArg);
void* MAGIC_Triangle(s32 targetMask, s32 callbackArg);
void* MAGIC_Tsurara(s32 targetMask, s32 callbackArg);
void* MAGIC_Utagoe(s32 targetMask, s32 callbackArg);
void* MAGIC_Veget(s32 targetMask, s32 callbackArg);
void* MAGIC_Veget_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Veget_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Veget_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Veget_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Veget_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Veget_7(s32 targetMask, s32 callbackArg);
void* MAGIC_Veget_8(s32 targetMask, s32 callbackArg);
void* MAGIC_WWind(s32 targetMask, s32 callbackArg);
void* MAGIC_Wall(s32 targetMask, s32 callbackArg);
void* MAGIC_Whirl(s32 targetMask, s32 callbackArg);
void* MAGIC_Wlaser(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_10(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_11(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_12(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_13(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_14(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_15(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_7(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_8(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpba_9(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_10(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_11(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_12(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_13(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_7(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_8(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpbi_9(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_10(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_11(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_12(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_13(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_14(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_15(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_7(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_8(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpcu_9(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_10(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_11(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_7(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_8(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpea_9(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_10(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_11(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_12(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_13(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_7(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_8(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpke_9(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_10(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_11(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_12(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_13(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_14(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_7(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_8(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpsi_9(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_10(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_11(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_12(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_13(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_14(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_3(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_4(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_5(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_6(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_7(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_8(s32 targetMask, s32 callbackArg);
void* MAGIC_Wpyu_9(s32 targetMask, s32 callbackArg);
void* MAGIC_Yami(s32 targetMask, s32 callbackArg);
void* MAGIC_YuWaku(s32 targetMask, s32 callbackArg);
void* MAGIC_Zenbaku(s32 targetMask, s32 callbackArg);

#if defined(RETAIL) || defined(BATTLE_POST_JP)
// Effects added after the first Japanese release
void* MAGIC_Antlion(s32 targetMask, s32 callbackArg);
void* MAGIC_Beam(s32 targetMask, s32 callbackArg);
void* MAGIC_Beam_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Dia(s32 targetMask, s32 callbackArg);
void* MAGIC_LastDisc(s32 targetMask, s32 callbackArg);
void* MAGIC_Sting(s32 targetMask, s32 callbackArg);
void* MAGIC_Sting_2(s32 targetMask, s32 callbackArg);
void* MAGIC_Wep3(s32 targetMask, s32 callbackArg);
void* MAGIC_Wep4(s32 targetMask, s32 callbackArg);
#endif

#endif
