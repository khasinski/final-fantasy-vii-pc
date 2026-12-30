#ifndef RETAIL_SNOW_SECTIONS_DATA_H
#define RETAIL_SNOW_SECTIONS_DATA_H

#include "sections.h"

// Where the sections of the course place their props, by the number of the section.
extern SnowPos g_SnowPos8[], g_SnowPos15[], g_SnowPos16[], g_SnowPos20[], g_SnowPos26[], g_SnowPos31[], g_SnowPos32[];
extern SnowPos g_SnowPos40[], g_SnowPos48[], g_SnowPos50[], g_SnowPos56[], g_SnowPos58[], g_SnowPos61[], g_SnowPos63[];
extern SnowPos g_SnowPos66[], g_SnowPos73[], g_SnowPos74[], g_SnowPos75[], g_SnowPos76[], g_SnowPos79[], g_SnowPos85[];
extern SnowPos g_SnowPos115[], g_SnowPos132[], g_SnowPos133[], g_SnowPos138[], g_SnowPos146[], g_SnowPos148[];
extern SnowPos g_SnowPos156[], g_SnowPos161[], g_SnowPos163[], g_SnowPos236[], g_SnowPos239[], g_SnowPos243[];
extern SnowPos g_SnowPos248[], g_SnowPos252[], g_SnowPos256[], g_SnowPos265[], g_SnowPos269[], g_SnowPos270[];
extern SnowPos g_SnowPos277[], g_SnowPos301[], g_SnowPos316[], g_SnowPos317[], g_SnowPos318[], g_SnowPos319[];
extern SnowPos g_SnowPos320[], g_SnowPos321[], g_SnowPos322[], g_SnowPos323[], g_SnowPos324[], g_SnowPos325[];
extern SnowPos g_SnowPos326[], g_SnowPos327[], g_SnowPos329[], g_SnowPos330[], g_SnowPos331[], g_SnowPos332[];
extern SnowPos g_SnowPos333[], g_SnowPos334[], g_SnowPos335[], g_SnowPos336[], g_SnowPos337[], g_SnowPos338[];
extern SnowPos g_SnowPos340[], g_SnowPos342[], g_SnowPos344[], g_SnowPos346[], g_SnowPos371[], g_SnowPos373[];
extern SnowPos g_SnowPos375[], g_SnowPos377[], g_SnowPos379[], g_SnowPos381[], g_SnowPos383[], g_SnowPos385[];
extern SnowPos g_SnowPos387[], g_SnowPos389[], g_SnowPos391[], g_SnowPos393[], g_SnowPos401[], g_SnowPos415[];
extern SnowPos g_SnowPos416[], g_SnowPos417[], g_SnowPos424[], g_SnowPos425[], g_SnowPos426[], g_SnowPos427[];
extern SnowPos g_SnowPos428[], g_SnowPos429[], g_SnowPos430[], g_SnowPos431[], g_SnowPos432[], g_SnowPos439[];
extern SnowPos g_SnowPos440[], g_SnowPos441[], g_SnowPos442[], g_SnowPos465[], g_SnowPos467[], g_SnowPos468[];
extern SnowPos g_SnowPos469[], g_SnowPos470[], g_SnowPos473[], g_SnowPos474[], g_SnowPos475[], g_SnowPos477[];
extern SnowPos g_SnowPos478[], g_SnowPos479[], g_SnowPos480[], g_SnowPos483[], g_SnowPos484[], g_SnowPos485[];
extern SnowPos g_SnowPos486[], g_SnowPos487[], g_SnowPos488[], g_SnowPos489[], g_SnowPos490[], g_SnowPos501[];
extern SnowPos g_SnowPos557[], g_SnowPos558[], g_SnowPos559[], g_SnowPos560[], g_SnowPos561[];
extern SnowIciclePos g_SnowPos519[], g_SnowPos520[], g_SnowPos525[], g_SnowPos526[], g_SnowPos527[], g_SnowPos528[];
extern SnowIciclePos g_SnowPos529[], g_SnowPos530[], g_SnowPos531[], g_SnowPos532[], g_SnowPos533[], g_SnowPos534[];
extern SnowIciclePos g_SnowPos535[], g_SnowPos536[];

// Routes, see SnowSpawnPatrol and SnowSpawnWalker.
extern s32 g_SnowPos358[][8], g_SnowPos359[][8], g_SnowPos360[][8], g_SnowPos361[][8], g_SnowPos362[][8];
extern s32 g_SnowPos363[][8], g_SnowPos374[][7], g_SnowPos376[][7], g_SnowPos380[][7], g_SnowPos384[][7];
extern s32 g_SnowPos394[][7];

extern SnowOffset g_SnowRowTreeOffsets[4][4];
extern s16 g_SnowRowTreeShift[5];
extern s16 g_SnowRowTreeShiftIndex;
extern s16 g_SnowMaxHeights[12];

#endif
