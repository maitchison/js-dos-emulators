// fury: the scalers for the lite build, in place of src/gui/render_scalers.cpp.
//
// The page always takes 32-bit frames and does its own scaling, so only the 1x
// scaler and the two for double-width and double-height modes, all to 32 bits, are
// here. The larger ones are 1x under another name: scaler=normal2x draws at 1x.

#include "dosbox.h"
#include "render.h"
#include <string.h>

uint8_t Scaler_Aspect[SCALER_MAXHEIGHT];
uint16_t Scaler_ChangedLines[SCALER_MAXHEIGHT];
Bitu Scaler_ChangedLineIndex;

static union {
	uint32_t b32 [4][SCALER_MAXWIDTH*3];
	uint16_t b16 [4][SCALER_MAXWIDTH*3];
	uint8_t b8 [4][SCALER_MAXWIDTH*3];
} scalerWriteCache;
scalerSourceCache_t scalerSourceCache;

#define _conc3(A,B,C) A ## B ## C
#define _conc5(A,B,C,D,E) A ## B ## C ## D ## E
#define _conc7(A,B,C,D,E,F,G) A ## B ## C ## D ## E ## F ## G
#define conc3(A,B,C) _conc3(A,B,C)
#define conc3d(A,B,C) _conc5(A,_,B,_,C)
#define conc4d(A,B,C,D) _conc7(A,_,B,_,C,_,D)

static INLINE void BituMove( void *_dst, const void * _src, Bitu size) {
	Bitu * dst=(Bitu *)(_dst);
	const Bitu * src=(Bitu *)(_src);
	size/=sizeof(Bitu);
	for (Bitu x=0; x<size;x++)
		dst[x] = src[x];
}

static INLINE void ScalerAddLines( Bitu changed, Bitu count ) {
	if ((Scaler_ChangedLineIndex & 1) == changed ) {
		Scaler_ChangedLines[Scaler_ChangedLineIndex] += (uint16_t)count;
	} else {
		Scaler_ChangedLines[++Scaler_ChangedLineIndex] = (uint16_t)count;
	}
	render.scale.outWrite += render.scale.outPitch * count;
}

#define DBPP 32
#define SBPP 8
#include "../../dosbox-x/src/gui/render_templates.h"
#undef SBPP
#define SBPP 9
#include "../../dosbox-x/src/gui/render_templates.h"
#undef SBPP
#define SBPP 15
#include "../../dosbox-x/src/gui/render_templates.h"
#undef SBPP
#define SBPP 16
#include "../../dosbox-x/src/gui/render_templates.h"
#undef SBPP
#define SBPP 32
#include "../../dosbox-x/src/gui/render_templates.h"
#undef SBPP

#define LINES(NAME,S) {			\
{ nullptr, nullptr, nullptr, NAME##_8_32_##S },		\
{ nullptr, nullptr, nullptr, NAME##_15_32_##S },	\
{ nullptr, nullptr, nullptr, NAME##_16_32_##S },	\
{ nullptr, nullptr, nullptr, NAME##_32_32_##S },	\
{ nullptr, nullptr, nullptr, NAME##_9_32_##S } }

#define SCALER(VAR,NAME,XS,YS) ScalerSimpleBlock_t VAR = {	\
	"Normal", GFX_CAN_32|GFX_NORMALSCALE, XS, YS, LINES(NAME,L), LINES(NAME,R) }

SCALER(ScaleNormal1x,   Normal1x, 1, 1);
SCALER(ScaleNormalDw,   NormalDw, 2, 1);
SCALER(ScaleNormalDh,   NormalDh, 1, 2);
SCALER(ScaleNormal2x,   Normal1x, 1, 1);
SCALER(ScaleNormal3x,   Normal1x, 1, 1);
SCALER(ScaleNormal4x,   Normal1x, 1, 1);
SCALER(ScaleNormal5x,   Normal1x, 1, 1);
SCALER(ScaleNormal2xDw, NormalDw, 2, 1);
SCALER(ScaleNormal2xDh, NormalDh, 1, 2);
