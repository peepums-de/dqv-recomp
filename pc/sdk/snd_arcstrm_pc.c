// PC build: portable C for the function of
// libs/NitroSystem/src/snd/snd_arcstrm.c whose DQV body is ARM (Thumb)
// assembly (docs/PC.md): the stream thread's data request handler (reads
// stream blocks from the file, decodes IMA-ADPCM). Same name and signature;
// the asm there is the reference.
#include "../../libs/NitroSystem/src/snd/snd_internal.h"

/* ---- the structures of snd_arcstrm.c this function uses (same layout) ---- */

typedef struct UnkSndFader {
    /* 0x00 */ s32 origin;
    /* 0x04 */ s32 target;
    /* 0x08 */ s32 counter;
    /* 0x0C */ s32 frames;
} UnkSndFader;

typedef struct UnkSndStrm {
    /* 0x00 */ u8 unk_00[0x5C];
} UnkSndStrm;

typedef struct UnkSndAdpcmState {
    /* 0x00 */ s16 pred;
    /* 0x02 */ u8 index;
    /* 0x03 */ u8 unk_03;
} UnkSndAdpcmState;

struct UnkSndArcStrm;
struct UnkSndArcStrmHandle;

typedef BOOL (*UnkSndArcStrmOpenFunc)(struct UnkSndArcStrm* strm, u32 fileId);
typedef void (*UnkSndArcStrmCloseFunc)(struct UnkSndArcStrm* strm);
typedef s32 (*UnkSndArcStrmReadFunc)(struct UnkSndArcStrm* strm, void* dst, s32 size, u32 offset);

typedef struct UnkSndArcStrmPos {
    /* 0x00 */ int no;
    /* 0x04 */ u32 offset;
} UnkSndArcStrmPos;

typedef void (*UnkSndArcStrmDataCallback)(int status, int chNum, void** buffer, u32 len, int format, void* arg);
typedef BOOL (*UnkSndArcStrmNextCallback)(int status, UnkSndArcStrmPos* cur, UnkSndArcStrmPos* next, void* arg);

typedef struct UnkSndArcStrm {
    /* 0x000 */ UnkSndStrm strm;
    /* 0x05C */ FS_File file;
    /* 0x0A4 */ u32 fileOffset;
    /* 0x0A8 */ u8 header[0x18];
    /* 0x0C0 */ u8 format;
    /* 0x0C1 */ u8 loop;
    /* 0x0C2 */ u8 channels;
    /* 0x0C3 */ u8 unk_c3;
    /* 0x0C4 */ u16 sampleRate;
    /* 0x0C6 */ u16 timer;
    /* 0x0C8 */ u32 loopStart;
    /* 0x0CC */ u32 sampleCount;
    /* 0x0D0 */ u32 dataOffset;
    /* 0x0D4 */ u32 blockCount;
    /* 0x0D8 */ u32 blockSize;
    /* 0x0DC */ u32 blockSamples;
    /* 0x0E0 */ u32 lastBlockSize;
    /* 0x0E4 */ u32 lastBlockSamples;
    /* 0x0E8 */ UnkSndFader fader;
    /* 0x0F8 */ UnkSndAdpcmState adpcmState[6];
    /* 0x110 */ BOOL active : 1;
    /* 0x110 */ BOOL started : 1;
    /* 0x110 */ BOOL startRequest : 1;
    /* 0x110 */ BOOL fadeStop : 1;
    /* 0x110 */ BOOL seekDecode : 1;
    /* 0x110 */ BOOL dataEnd : 1;
    /* 0x110 */ BOOL mono : 1;
    /* 0x114 */ volatile int stopWait;
    /* 0x118 */ BOOL prepared;
    /* 0x11C */ int requestCount;
    /* 0x120 */ int channelLockCount;
    /* 0x124 */ u8 chNum;
    /* 0x125 */ u8 unk_125;
    /* 0x126 */ u8 chNo[6];
    /* 0x12C */ void* buffer;
    /* 0x130 */ u32 bufSize;
    /* 0x134 */ UnkSndArcStrmDataCallback dataCallback;
    /* 0x138 */ void* dataCallbackArg;
    /* 0x13C */ UnkSndArcStrmNextCallback nextCallback;
    /* 0x140 */ void* nextCallbackArg;
    /* 0x144 */ int strmNo;
    /* 0x148 */ int playerNo;
    /* 0x14C */ struct UnkSndArcStrmHandle* handle;
    /* 0x150 */ int prio;
    /* 0x154 */ int playerVolume;
    /* 0x158 */ int volume;
    /* 0x15C */ int curVolume;
    /* 0x160 */ u32 curPos;
    /* 0x164 */ UnkSndArcStrmOpenFunc openFunc;
    /* 0x168 */ UnkSndArcStrmCloseFunc closeFunc;
    /* 0x16C */ UnkSndArcStrmReadFunc readFunc;
    /* 0x170 */ UnkSndArcStrmCloseFunc stopFunc;
} UnkSndArcStrm; // size 0x174

typedef struct UnkSndArcStrmRequest {
    /* 0x00 */ UnkLink link;
    /* 0x08 */ UnkSndArcStrm* strm;
    /* 0x0C */ int status;
    /* 0x10 */ int chNum;
    /* 0x14 */ void* buffer[6];
    /* 0x2C */ u32 len;
} UnkSndArcStrmRequest; // size 0x30

typedef struct UnkSndArcStrmWork {
    /* 0x00 */ BOOL initialized;
    /* 0x04 */ void* thread;      // optional second thread (UnkSndArcStrmThread*)
    /* 0x08 */ u8* adpcmBuffer;
} UnkSndArcStrmWork;

typedef char UnkSndArcStrmSizeCheck[(sizeof(UnkSndArcStrm) == 0x174 && sizeof(UnkSndArcStrmRequest) == 0x30) ? 1 : -1];

// sample format passed to the data callback
enum {
    UNK_SND_STRM_FORMAT_PCM8,
    UNK_SND_STRM_FORMAT_PCM16
};

/* stream data formats (strm->format) */
#define STRM_FORMAT_PCM8   0
#define STRM_FORMAT_PCM16  1
#define STRM_FORMAT_ADPCM  2

/* ---- defined in snd_arcstrm.c ---- */
extern UnkSndArcStrmWork data_021132d0;    // work: adpcmBuffer
extern OSMutex data_021132e8;              // ADPCM buffer mutex
extern const s8 data_020ba6e8[16];         // IMA-ADPCM index adjustment per 4-bit sample
extern const s16 data_020ba6f8[89];        // IMA-ADPCM step sizes
void func_020766b0(UnkSndArcStrm* strm);   // asks for the next stream (nextCallback)

/* Decodes one 4-bit IMA-ADPCM sample. */
static s16 DecodeAdpcm(UnkSndAdpcmState* state, u32 data)
{
    int index = state->index;
    int pred = state->pred;
    int step = data_020ba6f8[index];
    int diff;

    data &= 0xF;
    diff = step >> 3;
    if (data & 4) {
        diff += step;
    }
    if (data & 2) {
        diff += step >> 1;
    }
    if (data & 1) {
        diff += step >> 2;
    }

    if (data & 8) {
        pred -= diff;
        if (pred < -0x8000) {
            pred = -0x8000;
        }
    } else {
        pred += diff;
        if (pred > 0x7FFF) {
            pred = 0x7FFF;
        }
    }

    index += data_020ba6e8[data];
    if (index < 0) {
        index = 0;
    } else if (index > 88) {
        index = 88;
    }

    state->pred = (s16)pred;
    state->index = (u8)index;
    return (s16)pred;
}

/* Decodes samples [pos, end) of a block (nibble pos of src: low nibble first) into dst. */
static void DecodeAdpcmBlock(UnkSndAdpcmState* state, const u8* src, s16* dst, u32 pos, u32 end)
{
    if (pos & 1) {
        *dst++ = DecodeAdpcm(state, *src >> 4);
        pos++;
        src++;
    }

    while (pos < (end & ~1u)) {
        *dst++ = DecodeAdpcm(state, *src);
        *dst++ = DecodeAdpcm(state, *src >> 4);
        pos += 2;
        src++;
    }

    if (pos < end) {
        *dst = DecodeAdpcm(state, *src);
    }
}

/* Fills the request's buffers (request->len bytes per channel) from the stream. */
void func_020767f4(UnkSndArcStrmRequest* request)
{
    UnkSndArcStrm* strm = request->strm;
    u32 remain;
    u32 bufOffset;
    int i;

    if (strm->dataEnd && strm->stopWait > 0) {
        strm->stopWait--;
    }

    remain = request->len;
    bufOffset = 0;

    while (remain != 0) {
        u32 blockSamples;
        u32 curPos;
        u32 block;
        u32 samplesInBlock;
        u32 blockSize;
        u32 posInBlock;
        u32 copySamples;
        u32 copyBytes;
        u32 readSize = 0;
        u32 readOffset;
        u32 fileOffset;
        BOOL loopEnd;

        if (strm->dataEnd) {
            /* past the end: silence */
            for (i = 0; i < request->chNum; i++) {
                MI_CpuSet((u8*)request->buffer[i] + bufOffset, 0, remain);
            }
            break;
        }

        blockSamples = strm->blockSamples;
        curPos = strm->curPos;
        block = curPos / blockSamples;
        if (block < strm->blockCount - 1) {
            blockSize = strm->blockSize;
            samplesInBlock = blockSamples;
        } else {
            blockSize = strm->lastBlockSize;
            samplesInBlock = strm->lastBlockSamples;
        }
        posInBlock = curPos - block * blockSamples;

        copySamples = remain;
        if (strm->format != STRM_FORMAT_PCM8) {
            copySamples = remain >> 1;
        }

        if (strm->seekDecode) {
            /* after a seek into an ADPCM block: decode from the block start up to the position first */
            if (posInBlock == 0) {
                strm->seekDecode = FALSE;
            } else {
                copySamples = posInBlock;
                posInBlock = 0;
            }
        }

        loopEnd = FALSE;
        if (posInBlock + copySamples >= samplesInBlock) {
            copySamples = samplesInBlock - posInBlock;
            if (block >= strm->blockCount - 1) {
                if (strm->loop) {
                    loopEnd = TRUE;
                } else {
                    strm->dataEnd = TRUE;
                }
            }
        }

        copyBytes = copySamples;
        readOffset = posInBlock;
        switch (strm->format) {
        case STRM_FORMAT_PCM8:
            readSize = copySamples;
            break;
        case STRM_FORMAT_PCM16:
            readOffset = posInBlock * 2;
            copyBytes = copySamples * 2;
            readSize = copyBytes;
            break;
        case STRM_FORMAT_ADPCM:
            /* 2 samples per byte; a block starts with its 4-byte ADPCM state */
            readOffset = posInBlock >> 1;
            readSize = ((posInBlock + copySamples + 1) >> 1) - readOffset;
            if (posInBlock == 0) {
                readSize += 4;
            } else {
                readOffset += 4;
            }
            copyBytes *= 2;
            break;
        }

        /* the channels' blocks are interleaved: block * channels, then channel i */
        fileOffset = readOffset + strm->channels * (strm->blockSize * block) + strm->dataOffset;

        for (i = 0; i < request->chNum; i++) {
            UnkSndAdpcmState* state = &strm->adpcmState[i];
            void* buf = (u8*)request->buffer[i] + bufOffset;

            if (i < strm->channels) {
                void* readBuf = buf;

                if (strm->format == STRM_FORMAT_ADPCM) {
                    OS_LockMutex(&data_021132e8);
                    readBuf = data_021132d0.adpcmBuffer;
                }

                if ((u32)strm->readFunc(strm, readBuf, (s32)readSize, fileOffset + i * blockSize) != readSize) {
                    strm->dataEnd = TRUE;
                    copyBytes = 0;
                    copySamples = 0;
                    loopEnd = FALSE;
                    if (strm->format == STRM_FORMAT_ADPCM) {
                        OS_UnlockMutex(&data_021132e8);
                    }
                    break;
                }

                if (strm->format == STRM_FORMAT_ADPCM) {
                    const u8* src = data_021132d0.adpcmBuffer;

                    if (posInBlock == 0) {
                        *state = *(const UnkSndAdpcmState*)src;
                        src += sizeof(UnkSndAdpcmState);
                    }
                    DecodeAdpcmBlock(state, src, (s16*)buf, posInBlock, posInBlock + copySamples);
                    OS_UnlockMutex(&data_021132e8);
                }
            } else if (strm->mono) {
                MI_CpuSet(buf, 0, copyBytes);
            } else {
                /* the request has more channels than the stream: silence (mono) or a copy of channel 0 */
                MI_CpuCopyU8((u8*)request->buffer[0] + bufOffset, buf, copyBytes);
            }
        }

        if (strm->seekDecode) {
            /* that pass only primed the ADPCM state: the next pass decodes from the position again */
            strm->seekDecode = FALSE;
        } else {
            if (loopEnd) {
                strm->curPos = strm->loopStart;
            } else {
                strm->curPos += copySamples;
            }
            bufOffset += copyBytes;
            remain -= copyBytes;
            if (strm->dataEnd && strm->nextCallback != NULL) {
                func_020766b0(strm);
            }
        }
    }

    if (strm->dataCallback != NULL) {
        strm->dataCallback(request->status, request->chNum, request->buffer, request->len,
                           (strm->format == STRM_FORMAT_PCM8) ? UNK_SND_STRM_FORMAT_PCM8 : UNK_SND_STRM_FORMAT_PCM16,
                           strm->dataCallbackArg);
    }

    for (i = 0; i < request->chNum; i++) {
        DC_PurgeRange(request->buffer[i], request->len);
    }

    if (request->status == 0) {
        strm->prepared = TRUE;
    }
}
