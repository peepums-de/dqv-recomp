#pragma once

// NitroSystem sound functions (DQV's addresses) without a name in the libs headers
extern "C" {
    void func_020731e4(void);                                       // NNS_SndMain
    void func_02073370(int playerNo, int count);                    // NNS_SndPlayerSetPlayableSeqCount
    void func_02073390(int playerNo, unsigned int chBitFlag);       // NNS_SndPlayerSetAllocatableChannel
    void func_0207343c(void* handle, int fadeFrame);                // NNS_SndPlayerStopSeq
    void func_0207b510(void* handle, int flag);                     // NNS_SndPlayerPause
    void func_0207344c(void* handle);                               // NNS_SndHandleInit
    int func_02073478(int seqNo);                                   // NNS_SndPlayerCountPlayingSeqBySeqNo
    void func_020734cc(void* handle, int volume);                   // NNS_SndPlayerSetVolume
    void func_020734e0(void* handle, int volume);                   // NNS_SndPlayerSetInitialVolume
    void func_0207b59c(void* handle, unsigned int trackBitMask, int pan);  // NNS_SndPlayerSetTrackPan
    int func_02073564(void* handle);                                // NNS_SndHandleIsValid
    void func_020741d0(int level);
    void func_02074550(void* arc, void* file, void* heap, int flag);        // NNS_SndArcInit
    void* func_02074bd8(void* memory, unsigned int size);           // NNS_SndHeapCreate
    void func_02074c60(void* heap);                                 // NNS_SndHeapClear
    int func_0207c70c(void* heap);                                  // NNS_SndHeapSaveState
    void func_0207c740(void* heap, int level);                      // NNS_SndHeapLoadState
    int func_02074e50(int no, void* heap);                         // NNS_SndArcLoadSeqArc
    int func_02074e7c(int no, void* heap);
    int func_0207c87c(int seqNo, int loadFlag, void* heap);         // NNS_SndArcLoadSeqEx
    void func_02075780(void* heap);                                 // NNS_SndArcPlayerSetup
    int func_0207581c(void* handle, int seqNo);                     // NNS_SndArcPlayerStartSeq
    int func_02075864(void* handle, int seqArcNo, int index);       // NNS_SndArcPlayerStartSeqArc
    int func_0207cf2c(void* handle, int playerNo, int bankNo, int playerPrio, int seqArcNo, int index);  // NNS_SndArcPlayerStartSeqArcEx
    int func_02075aa4(int threadPrio, void* heap);                  // NNS_SndArcStrmInit
    void func_02075cec(void* handle, int strmNo, int offset);       // NNS_SndArcStrmStart
    void func_02075d14(void* handle, int fadeFrame);                // NNS_SndArcStrmStop
    void func_02075d30(void* handle, int volume);                   // NNS_SndStrmHandleSetVolume
    void func_02075d44(void* handle);                               // NNS_SndStrmHandleInit
    int func_0207d29c(void* handle);                                // NNS_SndHandleIsValid (stream)
}
