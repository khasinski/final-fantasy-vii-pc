//! PSYQ=3.6 CC1=2.6.3 COMM=true
#define SNOW_SECOND_COURSE
#include "records.h"
#include "sections_data.h"
#include "../snobo/tile.h"

void SnowSection221(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, g_SnowPillars221);
        SnowSpawnBalloon(section, g_SnowBalloons221);
    }
}

void SnowSection222(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, g_SnowPillars222);
    }
}

void SnowSection224(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, g_SnowPillars224);
    }
}

void SnowSection225(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, g_SnowPillars225);
    }
}

void SnowSection226(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, g_SnowPillars226);
        SnowSpawnBalloon(section, g_SnowBalloons226);
    }
}

void SnowSection227(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, g_SnowPillars227);
    }
}

void SnowSection228(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, g_SnowPillars228);
    }
}

void SnowSection229(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnPillar(section, g_SnowPillars229);
        SnowSpawnPillar(section, &g_SnowPillars229[1]);
    }
}

void SnowSection233(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons233);
    }
}

void SnowSection237(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti237);
    }
    SnowCheckFall(section);
}

void SnowSection238(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti238);
    }
    SnowCheckFall(section);
}

void SnowSection239(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti239);
    }
    SnowCheckFall(section);
}

void SnowSection240(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti240);
    }
    SnowCheckFall(section);
}

void SnowSection241(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti241);
    }
    SnowCheckFall(section);
}

void SnowSection242(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti242);
        SnowSpawnBalloon(section, g_SnowBalloons242);
    }
    SnowCheckFall(section);
}

void SnowSection243(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti243);
    }
    SnowCheckFall(section);
}

void SnowSection244(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti244);
    }
    SnowCheckFall(section);
}

void SnowSection245(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti245);
    }
    SnowCheckFall(section);
}

void SnowSection248(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons248);
    }
}

void SnowSection252(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti252);
    }
    SnowCheckFall(section);
}

void SnowSection253(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti253);
        SnowSpawnCactus(section, &g_SnowCacti253[1]);
    }
    SnowCheckFall(section);
}

void SnowSection254(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons254);
    }
    SnowCheckFall(section);
}

void SnowSection255(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti255);
        SnowSpawnCactus(section, &g_SnowCacti255[1]);
    }
    SnowCheckFall(section);
}

void SnowSection256(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti256);
    }
    SnowCheckFall(section);
}

void SnowSection257(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti257);
        SnowSpawnCactus(section, &g_SnowCacti257[1]);
    }
    SnowCheckFall(section);
}

void SnowSection258(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti258);
        SnowSpawnCactus(section, &g_SnowCacti258[1]);
    }
    SnowCheckFall(section);
}

void SnowSection259(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti259);
    }
    SnowCheckFall(section);
}

void SnowSection260(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti260);
        SnowSpawnCactus(section, &g_SnowCacti260[1]);
        SnowSpawnBalloon(section, g_SnowBalloons260);
    }
    SnowCheckFall(section);
}

void SnowSection261(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti261);
    }
    SnowCheckFall(section);
}

void SnowSection262(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti262);
    }
    SnowCheckFall(section);
}

void SnowSection265(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons265);
    }
}

void SnowSection269(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti269);
        SnowSpawnCactus(section, &g_SnowCacti269[1]);
        SnowSpawnCactus(section, &g_SnowCacti269[2]);
    }
    SnowCheckFall(section);
}

void SnowSection270(s32 section, s32 enter) { SnowCheckFall(section); }

void SnowSection271(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons271);
    }
    SnowCheckFall(section);
}

void SnowSection272(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti272);
        SnowSpawnCactus(section, &g_SnowCacti272[1]);
        SnowSpawnCactus(section, &g_SnowCacti272[2]);
    }
    SnowCheckFall(section);
}

void SnowSection273(s32 section, s32 enter) { SnowCheckFall(section); }

void SnowSection274(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons274);
    }
    SnowCheckFall(section);
}

void SnowSection275(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnCactus(section, g_SnowCacti275);
        SnowSpawnCactus(section, &g_SnowCacti275[1]);
        SnowSpawnCactus(section, &g_SnowCacti275[2]);
    }
    SnowCheckFall(section);
}

void SnowSection281(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons281);
    }
}

void SnowSection286(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons286);
    }
}

void SnowSection295(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons295);
    }
}

void SnowSection301(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons301);
        SnowSpawnCircler(section, g_SnowCirclers301);
        SnowSpawnCircler(section, &g_SnowCirclers301[1]);
    }
}

void SnowSection302(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHoverer(section, g_SnowHoverers302);
        SnowSpawnHoverer(section, &g_SnowHoverers302[1]);
    }
}

void SnowSection303(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHoverer(section, g_SnowHoverers303);
        SnowSpawnHoverer(section, &g_SnowHoverers303[1]);
    }
}

void SnowSection304(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHoverer(section, g_SnowHoverers304);
        SnowSpawnHoverer(section, &g_SnowHoverers304[1]);
    }
}

void SnowSection305(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHoverer(section, g_SnowHoverers305);
        SnowSpawnHoverer(section, &g_SnowHoverers305[1]);
    }
}

void SnowSection306(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHoverer(section, g_SnowHoverers306);
    }
}

void SnowSection307(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHoverer(section, g_SnowHoverers307);
        SnowSpawnHoverer(section, &g_SnowHoverers307[1]);
    }
}

void SnowSection309(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHopper(section, g_SnowHoppers309);
        SnowSpawnBalloon(section, g_SnowBalloons309);
        SnowSpawnLoose(section, g_SnowLooses309);
        SnowSpawnLoose(section, &g_SnowLooses309[1]);
    }
}

void SnowSection314(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnFigure(section, g_SnowFigures314);
    }
}

void SnowSection317(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses317);
    }
}

void SnowSection318(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons318);
    }
}

void SnowSection319(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses319);
    }
}

void SnowSection323(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons323);
        SnowSpawnLoose(section, g_SnowLooses323);
    }
}

void SnowSection326(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses326);
    }
}

void SnowSection328(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons328);
        SnowSpawnLoose(section, g_SnowLooses328);
        SnowSpawnLoose(section, &g_SnowLooses328[1]);
    }
}

void SnowSection332(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ332);
    }
}

void SnowSection333(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ333);
    }
}

void SnowSection334(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ334);
    }
}

void SnowSection335(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ335);
    }
}

void SnowSection336(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ336);
    }
}

void SnowSection337(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ337);
    }
}

void SnowSection338(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ338);
    }
}

void SnowSection339(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ339);
        SnowSpawnTreeMinusZ(section, &g_SnowTreesMinusZ339[1]);
    }
}

void SnowSection340(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ340);
        SnowSpawnTreeMinusZ(section, &g_SnowTreesMinusZ340[1]);
        SnowSpawnBalloon(section, g_SnowBalloons340);
    }
}

void SnowSection341(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ341);
    }
}

void SnowSection342(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ342);
    }
}

void SnowSection343(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ343);
    }
}

void SnowSection344(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ344);
    }
}

void SnowSection345(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ345);
    }
}

void SnowSection346(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ346);
        SnowSpawnTreeMinusZ(section, &g_SnowTreesMinusZ346[1]);
    }
}

void SnowSection347(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ347);
    }
}

void SnowSection348(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ348);
    }
}

void SnowSection349(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnTreeMinusZ(section, g_SnowTreesMinusZ349);
    }
}

void SnowSection350(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons350);
        SnowSpawnFigure(section, g_SnowFigures350);
    }
}

void SnowSection355(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons355);
    }
}

void SnowSection356(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHopper(section, g_SnowHoppers356);
    }
}

void SnowSection360(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons360);
    }
}

void SnowSection361(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHopper(section, g_SnowHoppers361);
    }
}

void SnowSection364(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnFigure(section, g_SnowFigures364);
    }
}

void SnowSection366(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHopper(section, g_SnowHoppers366);
    }
}

void SnowSection371(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons371);
    }
}

void SnowSection373(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHopper(section, g_SnowHoppers373);
    }
}

void SnowSection378(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnFigure(section, g_SnowFigures378);
    }
}

void SnowSection380(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHopper(section, g_SnowHoppers380);
    }
}

void SnowSection384(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons384);
    }
}

void SnowSection385(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHopper(section, g_SnowHoppers385);
    }
}

void SnowSection390(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons390);
    }
}

void SnowSection393(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons393);
    }
}

void SnowSection396(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons396);
    }
}

void SnowSection402(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons402);
    }
}

void SnowSection407(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnHopper(section, g_SnowHoppers407);
    }
}

void SnowSection410(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses410);
    }
}

void SnowSection416(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnFigure(section, g_SnowFigures416);
        SnowSpawnFigure(section, &g_SnowFigures416[1]);
    }
}

void SnowSection418(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons418);
    }
}

void SnowSection420(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnModel(section, g_SnowModels420);
    }
}

void SnowSection421(s32 section, s32 enter) {
    if (enter && g_SnowCourses[4].closed) {
        SnowSpawnModel(section, g_SnowModels421);
    }
}

void SnowSection425(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnModel(section, g_SnowModels425);
        if (g_SnowTimeTrial && g_SnowRecords[2][0].value != 0 && g_SnowRecords[2][0].value < SNOW_TRIAL_TIME3) {
            SnowSpawnBalloon(section, g_SnowBalloons425);
        }
    }
    if (!g_SnowTimerRunning && g_SnowCurSec == section) {
        g_SnowCourseChoice = 3;
        g_SnowTimerRunning = 1;
    }
}

void SnowSection431(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons431);
        SnowSpawnBalloon(section, &g_SnowBalloons431[1]);
    }
}

void SnowSection432(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons432);
        SnowSpawnBalloon(section, &g_SnowBalloons432[1]);
    }
}

void SnowSection433(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons433);
        SnowSpawnBalloon(section, &g_SnowBalloons433[1]);
    }
}

void SnowSection434(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons434);
        SnowSpawnBalloon(section, &g_SnowBalloons434[1]);
    }
}

void SnowSection437(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons437);
    }
}

void SnowSection454(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons454);
    }
}

void SnowSection459(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons459);
    }
}

void SnowSection463(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons463);
    }
}

void SnowSection467(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons467);
    }
}

void SnowSection473(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses473);
    }
}

void SnowSection488(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons488);
    }
}

void SnowSection493(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles493);
    }
}

void SnowSection494(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles494);
    }
}

void SnowSection495(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles495);
    }
}

void SnowSection496(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles496);
    }
}

void SnowSection497(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles497);
    }
}

void SnowSection498(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles498);
    }
}

void SnowSection499(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles499);
    }
}

void SnowSection500(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles500);
    }
}

void SnowSection501(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles501);
    }
}

void SnowSection502(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles502);
    }
}

void SnowSection503(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles503);
    }
}

void SnowSection504(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles504);
    }
}

void SnowSection505(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles505);
    }
}

void SnowSection506(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles506);
    }
}

void SnowSection507(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles507);
    }
}

void SnowSection508(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles508);
    }
}

void SnowSection509(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles509);
    }
}

void SnowSection510(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles510);
    }
}

void SnowSection513(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles513);
        SnowSpawnBalloon(section, g_SnowBalloons513);
    }
}

void SnowSection514(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles514);
    }
}

void SnowSection515(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles515);
    }
}

void SnowSection516(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles516);
    }
}

void SnowSection519(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnIcicle(section, g_SnowIcicles519);
        SnowSpawnBalloon(section, g_SnowBalloons519);
    }
}

void SnowSection532(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons532);
    }
}

void SnowSection537(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks537);
    }
}

void SnowSection539(s32 section, s32 enter) {}

void SnowSection540(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks540);
        SnowSpawnBalloon(section, g_SnowBalloons540);
    }
}

void SnowSection543(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks543);
    }
}

void SnowSection544(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks544);
    }
}

void SnowSection545(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks545);
    }
}

void SnowSection546(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons546);
    }
}

void SnowSection547(s32 section, s32 enter) {}

void SnowSection548(s32 section, s32 enter) {}

void SnowSection549(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks549);
    }
}

void SnowSection550(s32 section, s32 enter) {}

void SnowSection551(s32 section, s32 enter) {}

void SnowSection552(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks552);
    }
}

void SnowSection553(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks553);
        SnowSpawnBalloon(section, g_SnowBalloons553);
    }
}

void SnowSection554(s32 section, s32 enter) {}

void SnowSection557(s32 section, s32 enter) {}

void SnowSection560(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks560);
    }
}

void SnowSection561(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks561);
        SnowSpawnBalloon(section, g_SnowBalloons561);
    }
}

void SnowSection563(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRock(section, g_SnowRocks563);
        SnowSpawnRock(section, &g_SnowRocks563[1]);
    }
}

void SnowSection574(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses574);
    }
}

void SnowSection575(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons575);
    }
}

void SnowSection576(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses576);
    }
}

void SnowSection577(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses577);
    }
}

void SnowSection578(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons578);
    }
}

void SnowSection579(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses579);
    }
}

void SnowSection580(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses580);
    }
}

void SnowSection581(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons581);
    }
}

void SnowSection582(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnLoose(section, g_SnowLooses582);
    }
}

void SnowSection589(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons589);
    }
}

void SnowSection603(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRoller(section, g_SnowRollers603);
        SnowSpawnBalloon(section, g_SnowBalloons603);
    }
}

void SnowSection607(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRoller(section, g_SnowRollers607);
    }
}

void SnowSection611(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRoller(section, g_SnowRollers611);
        SnowSpawnRoller(section, &g_SnowRollers611[1]);
        SnowSpawnBalloon(section, g_SnowBalloons611);
    }
}

void SnowSection616(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRoller(section, g_SnowRollers616);
    }
}

void SnowSection620(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRoller(section, g_SnowRollers620);
        SnowSpawnRoller(section, &g_SnowRollers620[1]);
        SnowSpawnBalloon(section, g_SnowBalloons620);
    }
}

void SnowSection627(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRoller(section, g_SnowRollers627);
        SnowSpawnBalloon(section, g_SnowBalloons627);
    }
}

void SnowSection631(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnRoller(section, g_SnowRollers631);
    }
}

void SnowSection634(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnBalloon(section, g_SnowBalloons634);
    }
}

void SnowSection635(s32 section, s32 enter) {
    if (enter) {
        SnowSpawnModel(section, g_SnowModels635);
    }
}
