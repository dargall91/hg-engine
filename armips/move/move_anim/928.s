.nds
.thumb

.include "armips/include/animscriptcmd.s"

.create "build/move/move_anim/0_928", 0

a010_928:
    loadparticlefromspa 0, 212 // zap cannon particle
    loadparticlefromspa 1, 145 // Explosion SPA
    waitparticle
    
// shoot zap cannon particle out
    addparticle 0, 0, 17
    cmd37 6, 0, 2, 6, 1, 0, 0, "NaN", "NaN"
    wait 14

// hit
    callfunction 36, 5, 4, 0, 1, 11, 264, "NaN", "NaN", "NaN", "NaN", "NaN" // shake mon
    addparticle 1, 0, 4
    waitse 1993, 117, 5
    unloadparticle 0
    waitse 1993, 117, 10
    waitse 1993, 117, 15
    waitse 1993, 117, 20
    waitse 1993, 117, 25
    wait 30

    waitparticle
    unloadparticle 1
    waitstate
    end

.close
