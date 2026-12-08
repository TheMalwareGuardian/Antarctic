// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Utils Hooks
**/



// START -> LOCAL -----------------------------------------------------------------------------------------------------------------------------
// START -> LOCAL -----------------------------------------------------------------------------------------------------------------------------



#include <Modules/Module1_Boot/Utils/Utils06Hooks.h>



// --------------------------------------------------------------------------------------------------------------------------------------------
// ORIGINAL FUNCTIONS
// --------------------------------------------------------------------------------------------------------------------------------------------



// gBS->LoadImage()
EFI_IMAGE_LOAD Global_UtilsHooks_OriginalFunction_Uefi_BootServicesLoadImage = NULL;

// grubx64.efi->grub_efi_start_image()
VOID *Global_UtilsHooks_OriginalPointer_Grubx64_GrubEfiStartImage = NULL;
UINT8 Global_UtilsHooks_BackupBytes_Grubx64_GrubEfiStartImage[sizeof(Global_UtilsHooks_FauxCallHookTemplate)];
VOID* Global_UtilsHooks_HookAddress_Grubx64_GrubEfiStartImage;

// grubx64.efi -> grub_verifiers_open()
VOID* Global_UtilsHooks_OriginalPointer_Grubx64_GrubVerifiersOpen = NULL;
UINT8 Global_UtilsHooks_BackupBytes_Grubx64_GrubVerifiersOpen[sizeof(Global_UtilsHooks_FauxCallHookTemplate)] = {0};

// vmlinuz (kernel) -> zstd_decompress_dctx()
VOID* Global_UtilsHooks_OriginalPointer_Vmlinuz_ZstdDecompressDctx = NULL;
UINT8 Global_UtilsHooks_BackupBytes_Vmlinuz_ZstdDecompressDctx[sizeof(Global_UtilsHooks_FauxCallHookTemplate)];
VOID* Global_UtilsHooks_HookAddress_Vmlinuz_ZstdDecompressDctx;

// vmlinuz (kernel) -> unzstd()
VOID* Global_UtilsHooks_OriginalPointer_Vmlinuz_Unzstd = NULL;
UINT8 Global_UtilsHooks_BackupBytes_Vmlinuz_Unzstd[sizeof(Global_UtilsHooks_FauxCallHookTemplate)] = {0};
VOID* Global_UtilsHooks_HookAddress_Vmlinuz_Unzstd = NULL;

// vmlinux (kernel) -> module_sig_check()
VOID* Global_UtilsHooks_OriginalPointer_Vmlinux_ModuleSigCheck = NULL;
UINT8 Global_UtilsHooks_BackupBytes_Vmlinux_ModuleSigCheck[sizeof(Global_UtilsHooks_FauxCallHookTemplate)];
VOID* Global_UtilsHooks_HookAddress_Vmlinux_ModuleSigCheck;



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
