#pragma once
#include "physics/BlackHoleField.h"
#include "physics/AccretionDisk.h"

/**
 * Scene: holds all physical elements required for ray tracing.
 * Later you can add: ParticleSystem, nebula density, etc.
 */
struct Scene {
    BlackHoleField bh;
    AccretionDisk disk;
};

