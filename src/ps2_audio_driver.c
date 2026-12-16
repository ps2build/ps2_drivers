/*
# _____     ___ ____     ___ ____
#  ____|   |    ____|   |        | |____|
# |     ___|   |____ ___|    ____| |    \    PS2DEV Open Source Project.
#-----------------------------------------------------------------------
# Copyright 2005, ps2dev - http://www.ps2dev.org
# Licenced under GNU Library General Public License version 2
# Review ps2sdk README & LICENSE files for further details.
#
# PS2_AUDIO_DRIVER
*/

#include <stdint.h>
#include <stddef.h>
#include <ps2_audio_driver.h>
#include <irx_common_macros.h>

#include <sifrpc.h>
#include <loadfile.h>
#include <audio.h>

EXTERN_IRX(libsd_irx);
EXTERN_IRX(audio_irx);

#ifdef F_internals_ps2_audio_driver
enum AUDIO_INIT_STATUS __audio_init_status = AUDIO_INIT_STATUS_UNKNOWN;
DECL_IRX_VARS(libsd);
DECL_IRX_VARS(audio);
#else
extern enum AUDIO_INIT_STATUS __audio_init_status;
EXTERN_IRX_VARS(libsd);
EXTERN_IRX_VARS(audio);
#endif

#ifdef F_init_ps2_audio_driver
static enum AUDIO_INIT_STATUS loadIRXs(void) {
    /* LIBSD.IRX */
    if (CHECK_IRX_LOAD(libsd)) {
        __libsd_id = SifExecModuleBuffer(&libsd_irx, size_libsd_irx, 0, NULL, &__libsd_ret);
        if (CHECK_IRX_ERR(libsd))
            return AUDIO_INIT_STATUS_LIBSD_IRX_ERROR;
    }

    /* AUDIO.IRX */
    if (CHECK_IRX_LOAD(audio)) {
        __audio_id = SifExecModuleBuffer(&audio_irx, size_audio_irx, 0, NULL, &__audio_ret);
        if (CHECK_IRX_ERR(audio))
            return AUDIO_INIT_STATUS_AUDSRV_IRX_ERROR;
    }

    return AUDIO_INIT_STATUS_IRX_OK;
}

static enum AUDIO_INIT_STATUS initLibraries(void) {
    /* Connects libaudio to audio.irx */
    if (audio_init() != AUDIO_OK)
        return AUDIO_INIT_STATUS_EEAUDSRV_ERROR;

    return AUDIO_INIT_STATUS_OK;
}

enum AUDIO_INIT_STATUS init_audio_driver() {
    __audio_init_status = loadIRXs();
    if (__audio_init_status < 0)
        return __audio_init_status;

    __audio_init_status = initLibraries();

    return __audio_init_status;
}
#endif

#ifdef F_deinit_ps2_audio_driver
static void deinitLibraries(void) {
    audio_shutdown();
}

static void unloadIRXs(void) {
    /* AUDIO.IRX */
    if (CHECK_IRX_UNLOAD(audio)) {
        SifUnloadModule(__audio_id);
        RESET_IRX_VARS(audio);
    }

    /* LIBSD.IRX */
    if (CHECK_IRX_UNLOAD(libsd)) {
        SifUnloadModule(__libsd_id);
        RESET_IRX_VARS(libsd);
    }
}

void deinit_audio_driver() {
    deinitLibraries();
    unloadIRXs();
}
#endif
