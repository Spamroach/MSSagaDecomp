#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
void func_00540E20(f32 *outX, f32 *outY, f32 *outZ, f32 qx, f32 qy, f32 qz, f32 qw)
{
    f32 sinA;
    f32 cosA;
    f32 sinB;
    f32 cosB;
    f32 sinC;
    f32 cosC;
    f32 asinA;
    f32 asinB;
    f32 asinC;
    f32 angleA;
    f32 angleB;
    f32 angleC;
    s32 quadrant;

    sinA = (qz * qw + qx * qy) * -2.0f;
    if (1.0 - sinA * sinA >= 0.0) {
        cosA = sqrt(1.0 - sinA * sinA);
    } else {
        cosA = 0.0f;
    }
    if (0.0 - cos(1.5707963) < cosA && cosA < cos(1.5707963)) {
        if (cosA >= 0.0f) {
            cosA = cos(1.5707963);
        } else {
            cosA = 0.0 - cos(1.5707963);
        }
    }

    sinB = 2.0f * (qy * qw - qx * qz) / cosA;
    cosB = (qx * qx - qy * qy - qz * qz + qw * qw) / cosA;
    sinC = 2.0f * (qy * qz - qx * qw) / cosA;
    cosC = (qx * qx - qy * qy + qz * qz - qw * qw) / cosA;

    if (sinA > 1.0f) {
        sinA = 1.0f;
    }
    if (sinA < -1.0f) {
        sinA = -1.0f;
    }
    if (cosA > 1.0f) {
        cosA = 1.0f;
    }
    if (cosA < -1.0f) {
        cosA = -1.0f;
    }
    if (sinB > 1.0f) {
        sinB = 1.0f;
    }
    if (sinB < -1.0f) {
        sinB = -1.0f;
    }
    if (cosB > 1.0f) {
        cosB = 1.0f;
    }
    if (cosB < -1.0f) {
        cosB = -1.0f;
    }
    if (sinC > 1.0f) {
        sinC = 1.0f;
    }
    if (sinC < -1.0f) {
        sinC = -1.0f;
    }
    if (cosC > 1.0f) {
        cosC = 1.0f;
    }
    if (cosC < -1.0f) {
        cosC = -1.0f;
    }

    asinA = asin(sinA);
    asinB = asin(sinB);
    asinC = asin(sinC);

    quadrant = 0;
    if (sinA < 0.0f) {
        quadrant = 1;
    }
    if (cosA < 0.0f) {
        quadrant |= 2;
    }
    switch (quadrant) {
    case 0:
        angleA = asinA;
        break;
    case 1:
        angleA = asinA;
        break;
    case 2:
        angleA = 3.1415927f - asinA;
        break;
    case 3:
        angleA = -3.1415927f - asinA;
        break;
    }

    quadrant = 0;
    if (sinB < 0.0f) {
        quadrant = 1;
    }
    if (cosB < 0.0f) {
        quadrant |= 2;
    }
    switch (quadrant) {
    case 0:
        angleB = asinB;
        break;
    case 1:
        angleB = asinB;
        break;
    case 2:
        angleB = 3.1415927f - asinB;
        break;
    case 3:
        angleB = -3.1415927f - asinB;
        break;
    }

    quadrant = 0;
    if (sinC < 0.0f) {
        quadrant = 1;
    }
    if (cosC < 0.0f) {
        quadrant |= 2;
    }
    switch (quadrant) {
    case 0:
        angleC = asinC;
        break;
    case 1:
        angleC = asinC;
        break;
    case 2:
        angleC = 3.1415927f - asinC;
        break;
    case 3:
        angleC = -3.1415927f - asinC;
        break;
    }

    if (outX != NULL) {
        *outX = -angleC;
    }
    if (outY != NULL) {
        *outY = angleB;
    }
    if (outZ != NULL) {
        *outZ = angleA;
    }
}
