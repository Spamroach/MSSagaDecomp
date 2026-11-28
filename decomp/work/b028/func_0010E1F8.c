#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dSystemConfig {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} B3dSystemConfig;
extern void SYS_InitTask(void);
extern void MOVIE_InitSystem(void);
extern s32 B3D_InitSystem(void *work, B3dSystemConfig *config, s32 arg2, s32 arg3);
extern void FSF_Init(void);
extern void DISC_SetChannel(s32 channel);
extern void GAME_Main(Task *task);
extern s32 sceSifInitRpc(u32 mode);
extern s32 sceCdInit(s32 mode);
extern s32 sceCdMmode(s32 media);
extern s32 sceSifRebootIop(const char *img);
extern s32 sceSifSyncIop(void);
extern s32 sceFsReset(void);
extern void sceSifLoadFileReset(void);
extern s32 sceSifInitIopHeap(void);
extern s32 scePadInit(s32 mode);
extern s32 scePadPortOpen(s32 port, s32 slot, void *addr);
extern s32 AddIntcHandler(s32 cause, s32 (*handler)(s32 cause), s32 next);
extern s32 EnableIntc(s32 cause);
extern void func_0010F4F0(const char *path, const char *args);
extern void func_0010F930(void);
extern void MC_Init(void);
extern void DISC_SoundInit(void);
extern s32 B3D_GetWorkSize(B3dSystemConfig *config);
extern void SYS_InitDLL(void);
extern s32 func_0010F800(s32 cause);
extern volatile s32 D_00442CC0;
extern volatile s32 D_00442CC4;
extern volatile s32 D_00442CC8;
extern volatile s32 D_00442CCC;
extern volatile s32 D_00442CD0;
extern u8 D_00442CD4;
extern u8 D_00442CD6;
extern u8 D_00442CD7;
extern u8 D_00442CD8;
extern u8 D_00442CD9;
extern s32 D_00438660[2][4];
extern s32 D_00438640[2][4];
extern u8 D_004386C0[2][0x100];
extern s32 D_00285E10;
/* code */
/* Program start-up: clears system state, reboots the IOP and loads its modules, opens the pads and initializes all subsystems. */
void func_0010E1F8(void)
{
    B3dSystemConfig config;
    s32 port;
    s32 i;

    D_00442CC0 = 0;
    D_00442CC4 = 0;
    D_00442CCC = 0;
    D_00442CC8 = 1;
    D_00442CD6 = 0;
    D_00442CD4 = 0;
    D_00442CD0 = 0;
    D_00442CD7 = 0;
    D_00442CD8 = 0;
    D_00442CD9 = 0;
    for (port = 0; port < 2; port++) {
        for (i = 0; i < 4; i++) {
            D_00438640[port][i] = 0;
            D_00438660[port][i] = 0;
        }
    }
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(2);
    while (!sceSifRebootIop("cdrom0:\\IOP\\IOPRP280.IMG;1"));
    while (!sceSifSyncIop());
    sceSifInitRpc(0);
    sceFsReset();
    sceSifLoadFileReset();
    sceSifInitIopHeap();
    sceCdInit(0);
    sceCdMmode(2);
    func_0010F4F0("cdrom0:\\IOP\\SIO2MAN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\PADMAN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MCMAN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MCSERV.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\LIBSD.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\SDRDRV.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MODHSYN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MODMIDI.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\MODMSIN.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\CDVDSTM.IRX;1", "");
    func_0010F4F0("cdrom0:\\IOP\\CRI_ADXI.IRX;1", "spucore=1");
    func_0010F4F0("cdrom0:\\IOP\\RPGSND.IRX;1", "");
    scePadInit(0);
    scePadPortOpen(0, 0, D_004386C0[0]);
    scePadPortOpen(1, 0, D_004386C0[1]);
    SYS_InitTask();
    FIFO_Init((u8 *)0x780000, 0x9DD000);
    func_0010F930();
    MC_Init();
    SNDDRV_Init(0);
    DISC_SysInit(D_00285E10);
    DISC_SoundInit();
    DISC_SetChannel(0);
    MOVIE_InitSystem();
    config.unk0 = 0xD;
    config.unk4 = 0x119;
    config.unk8 = 0x67;
    config.unkC = 0;
    config.unk10 = 0xB5;
    config.unk14 = 0x15A;
    config.unk18 = 0x12;
    config.unk1C = 0x19;
    config.unk20 = 0x729;
    config.unk24 = 0x32;
    config.unk2C = 0x100;
    config.unk28 = 6;
    B3D_GetWorkSize(&config);
    B3D_InitSystem((void *)0x728000, &config, 0x4C, 0x100000);
    FSF_Init();
    SYS_InitDLL();
    *SYS_RgstTask(GAME_Main, 0x40, 0xFF)->state = 0;
    AddIntcHandler(2, func_0010F800, 0);
    EnableIntc(2);
}
