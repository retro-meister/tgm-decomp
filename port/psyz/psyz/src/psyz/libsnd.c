#include <psyz.h>
#include <libspu.h>
#include <libsnd.h>
#include <psyz/log.h>
#include "../../decomp/src/libspu/libspu_private.h"
#include "../../decomp/src/libsnd/libsnd_private.h"

#define LEN(x) ((s32)(sizeof(x) / sizeof(*(x))))
#define NUM_VOICES 24

typedef void (*SndSsMarkCallbackProc)(short seq_no, short sep_no, short data);

extern short _snd_seq_s_max;
extern short _snd_seq_t_max;
extern int _snd_ev_flag;
extern _SsFCALL SsFCALL;
extern SndSsMarkCallbackProc _SsMarkCallback[32][16];
extern unsigned int VBLANK_MINUS;
extern int _snd_openflag;

static void SetVoiceData(int nVoice, unsigned short* data) {
    for (int i = 0; i < 8; i++) {
        Psyz_SpuWrite(nVoice * 0x10 + i * 2, data[i]);
    }
}

static void SetStateData(unsigned short* data, unsigned nWords) {
    for (unsigned i = 0; i < nWords; i++) {
        Psyz_SpuWrite(0x180 + i * 2, data[i]);
    }
}

static unsigned short default_voice[] = {0, 0, 0x1000, 0x3000, 0x00BF, 0, 0, 0};
static unsigned short default_state[] = {
    0x3FFF, 0x3FFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
extern SPU_RXX* _svm_sreg;

void _SsInit(void) {
    int i, j;

    _svm_sreg = (SPU_RXX*)_spu_RXX;
    for (i = 0; i < NUM_VOICES; i++) {
        SetVoiceData(i, default_voice);
    }
    SetStateData(default_state, LEN(default_state));

    _SsVmInit(NUM_VOICES);
    for (j = 0; j < LEN(_SsMarkCallback); j++) {
        for (i = 0; i < LEN(*_SsMarkCallback); i++) {
            _SsMarkCallback[j][i] = NULL;
        }
    }

    VBLANK_MINUS = 60;
    _snd_openflag = 0;
    _snd_ev_flag = 0;
}

// void _SsVmFlush(void) { NOT_IMPLEMENTED; }

void _SsSeqPlay(short arg0, short arg1) { NOT_IMPLEMENTED; }

void _SsSndTempo(short arg0, short arg1) { NOT_IMPLEMENTED; }

void SsSetMarkCallback(
    short access_num, short seq_num, SsMarkCallbackProc proc) {
    NOT_IMPLEMENTED;
}

void SsSeqSetDecrescendo(short seq_access_num, short vol, long v_time) {
    NOT_IMPLEMENTED;
}

void _SsVmGetSeqVol(short seq_sep_no, short* voll, short* volr) {
    NOT_IMPLEMENTED;
}

void vmNoiseOn(char voice) { NOT_IMPLEMENTED; }

void SetAutoVol(short voice) { NOT_IMPLEMENTED; }

void SeAutoPan(short arg0, short arg1, short arg2, short arg3) {
    NOT_IMPLEMENTED;
}

void _SsNoteOn(short a0, short a1, unsigned char a2, unsigned char a3) {
    NOT_IMPLEMENTED;
}
void _SsSetProgramChange(short a0, short a1, unsigned char a2) {
    NOT_IMPLEMENTED;
}
void _SsGetMetaEvent(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsSetPitchBend(short a0, short a1) { NOT_IMPLEMENTED; }
void _SsSetControlChange(short a0, short a1, unsigned char a2) {
    NOT_IMPLEMENTED;
}
void _SsContBankChange(short a0, short a1) { NOT_IMPLEMENTED; }
void _SsContDataEntry(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsContMainVol(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsContPanpot(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsContExpression(short a0, short a1, unsigned char a2) {
    NOT_IMPLEMENTED;
}
void _SsContDamper(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsContExternal(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsContNrpn1(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsContNrpn2(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsContRpn1(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsContRpn2(short a0, short a1, unsigned char a2) { NOT_IMPLEMENTED; }
void _SsContResetAll(short a0, short a1) { NOT_IMPLEMENTED; }

void _SsSetNrpnVabAttr0(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr1(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr2(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr3(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr4(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr5(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr6(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr7(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr8(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr9(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr10(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr11(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr12(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr13(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr14(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr15(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr16(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr17(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr18(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}
void _SsSetNrpnVabAttr19(
    short a0, short a1, short a2, VagAtr a3, short a4, unsigned char a5) {
    NOT_IMPLEMENTED;
}

#include <string.h>

extern SPU_VOICE_REG _svm_sreg_buf[NUM_VOICES];
extern char _svm_sreg_dirty[NUM_VOICES];
extern unsigned short _svm_okon1, _svm_okon2, _svm_okof1, _svm_okof2;
extern unsigned short _svm_orev1, _svm_orev2;
extern struct SpuVoice _svm_voice[NUM_VOICES];
extern unsigned int _svm_envx_ptr;
extern int _svm_envx_hist[16];
extern short _svm_stereo_mono;
extern SpuReverbAttr _svm_rattr;
extern u8 _svm_vab_used[NUM_VAB];
extern char _SsVmMaxVoice;
extern u16 _svm_vab_count;
extern struct struct_svm _svm_cur;
extern short _svm_damper;
extern char _svm_auto_kof_mode;
extern VabHdr* _svm_vab_vh[NUM_VAB];
extern ProgAtr* _svm_vab_pg[NUM_VAB];
extern VagAtr* _svm_vab_tn[NUM_VAB];
extern unsigned _svm_vab_start[NUM_VAB];
extern s32 _svm_vab_total[NUM_VAB];
extern VabHdr* _svm_vh;
extern ProgAtr* _svm_pg;
extern VagAtr* _svm_tn;
extern u_long* _svm_vg;
extern struct SndSeqTickEnv _snd_seq_tick_env;

typedef struct {
    SPU_VOICE_REG sreg_buf[NUM_VOICES];
    char sreg_dirty[NUM_VOICES];
    unsigned short okon1, okon2, okof1, okof2, orev1, orev2;
    struct SpuVoice voice[NUM_VOICES];
    unsigned int envx_ptr;
    int envx_hist[16];
    short stereo_mono;
    SpuReverbAttr rattr;
    u8 vab_used[NUM_VAB];
    char max_voice;
    u16 vab_count;
    struct struct_svm cur;
    short damper;
    char auto_kof_mode;
    VabHdr* vab_vh[NUM_VAB];
    ProgAtr* vab_pg[NUM_VAB];
    VagAtr* vab_tn[NUM_VAB];
    unsigned vab_start[NUM_VAB];
    s32 vab_total[NUM_VAB];
    VabHdr* vh;
    ProgAtr* pg;
    VagAtr* tn;
    u_long* vg;
    struct SndSeqTickEnv tick_env;
    int ev_flag;
    int openflag;
    unsigned int vblank_minus;
} PsyzSndState;

size_t Psyz_SndStateSize(void) { return sizeof(PsyzSndState); }

void Psyz_SndSaveState(void* dst) {
    PsyzSndState s;
    memset(&s, 0, sizeof(s));
    memcpy(s.sreg_buf, _svm_sreg_buf, sizeof(s.sreg_buf));
    memcpy(s.sreg_dirty, _svm_sreg_dirty, sizeof(s.sreg_dirty));
    s.okon1 = _svm_okon1;
    s.okon2 = _svm_okon2;
    s.okof1 = _svm_okof1;
    s.okof2 = _svm_okof2;
    s.orev1 = _svm_orev1;
    s.orev2 = _svm_orev2;
    memcpy(s.voice, _svm_voice, sizeof(s.voice));
    s.envx_ptr = _svm_envx_ptr;
    memcpy(s.envx_hist, _svm_envx_hist, sizeof(s.envx_hist));
    s.stereo_mono = _svm_stereo_mono;
    s.rattr = _svm_rattr;
    memcpy(s.vab_used, _svm_vab_used, sizeof(s.vab_used));
    s.max_voice = _SsVmMaxVoice;
    s.vab_count = _svm_vab_count;
    s.cur = _svm_cur;
    s.damper = _svm_damper;
    s.auto_kof_mode = _svm_auto_kof_mode;
    memcpy(s.vab_vh, _svm_vab_vh, sizeof(s.vab_vh));
    memcpy(s.vab_pg, _svm_vab_pg, sizeof(s.vab_pg));
    memcpy(s.vab_tn, _svm_vab_tn, sizeof(s.vab_tn));
    memcpy(s.vab_start, _svm_vab_start, sizeof(s.vab_start));
    memcpy(s.vab_total, _svm_vab_total, sizeof(s.vab_total));
    s.vh = _svm_vh;
    s.pg = _svm_pg;
    s.tn = _svm_tn;
    s.vg = _svm_vg;
    s.tick_env = _snd_seq_tick_env;
    s.ev_flag = _snd_ev_flag;
    s.openflag = _snd_openflag;
    s.vblank_minus = VBLANK_MINUS;
    memcpy(dst, &s, sizeof(s));
}

void Psyz_SndLoadState(const void* src) {
    PsyzSndState s;
    memcpy(&s, src, sizeof(s));
    memcpy(_svm_sreg_buf, s.sreg_buf, sizeof(s.sreg_buf));
    memcpy(_svm_sreg_dirty, s.sreg_dirty, sizeof(s.sreg_dirty));
    _svm_okon1 = s.okon1;
    _svm_okon2 = s.okon2;
    _svm_okof1 = s.okof1;
    _svm_okof2 = s.okof2;
    _svm_orev1 = s.orev1;
    _svm_orev2 = s.orev2;
    memcpy(_svm_voice, s.voice, sizeof(s.voice));
    _svm_envx_ptr = s.envx_ptr;
    memcpy(_svm_envx_hist, s.envx_hist, sizeof(s.envx_hist));
    _svm_stereo_mono = s.stereo_mono;
    _svm_rattr = s.rattr;
    memcpy(_svm_vab_used, s.vab_used, sizeof(s.vab_used));
    _SsVmMaxVoice = s.max_voice;
    _svm_vab_count = s.vab_count;
    _svm_cur = s.cur;
    _svm_damper = s.damper;
    _svm_auto_kof_mode = s.auto_kof_mode;
    memcpy(_svm_vab_vh, s.vab_vh, sizeof(s.vab_vh));
    memcpy(_svm_vab_pg, s.vab_pg, sizeof(s.vab_pg));
    memcpy(_svm_vab_tn, s.vab_tn, sizeof(s.vab_tn));
    memcpy(_svm_vab_start, s.vab_start, sizeof(s.vab_start));
    memcpy(_svm_vab_total, s.vab_total, sizeof(s.vab_total));
    _svm_vh = s.vh;
    _svm_pg = s.pg;
    _svm_tn = s.tn;
    _svm_vg = s.vg;
    _snd_seq_tick_env = s.tick_env;
    _snd_ev_flag = s.ev_flag;
    _snd_openflag = s.openflag;
    VBLANK_MINUS = s.vblank_minus;
}
