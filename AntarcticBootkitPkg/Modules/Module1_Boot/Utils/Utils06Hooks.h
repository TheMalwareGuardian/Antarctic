// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Utils Hooks
**/



// --------------------------------------------------------------------------------------------------------------------------------------------
// HOOKS
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	Hook Template

	A "faux call" is a technique used in low-level programming and reverse engineering to divert or redirect a program's execution to a custom function or code snippet.
	
	The technique involves inserting machine instructions into a program's execution flow to force it to execute specific code at a particular point, rather than continuing with its normal flow. This is achieved by manipulating existing machine instructions or inserting new instructions that perform custom tasks.

	48 B8
	00 00 00 00 00 00 00 00
	50
	C3

	https://github.com/Mattiwatti/EfiGuard/blob/master/EfiGuardDxe/PatchBootmgr.c
**/
static CONST UINT8 Global_UtilsHooks_FauxCallHookTemplate[] = {
	0x48, 0xB8,                                             // mov rax,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,         // <addr>
	0x50,                                                   // push [e|r]ax
	0xC3                                                    // ret
};

// Offset
static CONST UINTN Global_UtilsHooks_FauxCallHookTemplateAddressOffset = 2;



// --------------------------------------------------------------------------------------------------------------------------------------------
// UEFI
// --------------------------------------------------------------------------------------------------------------------------------------------



// gBS->LoadImage()

// Loads an EFI image into memory.
// https://uefi.org/specs/UEFI/2.11/07_Services_Boot_Services.html#efi-boot-services-loadimage
extern EFI_IMAGE_LOAD Global_UtilsHooks_OriginalFunction_Uefi_BootServicesLoadImage;



// --------------------------------------------------------------------------------------------------------------------------------------------
// GRUBX64.EFI
// --------------------------------------------------------------------------------------------------------------------------------------------



// grubx64.efi -> grub_efi_start_image()

// Called by GRUB to hand off execution to a loaded EFI image. We hook this function to intercept control at the moment GRUB is about to launch the Linux kernel, giving us a window to apply further patches before the kernel takes over.

typedef
EFI_STATUS
(*Global_UtilsHooks_OriginalFunction_GrubEfiStartImage)
(
	IN				EFI_HANDLE					ImageHandle,
	OUT				UINTN						*ExitDataSize,
	OUT				CHAR16						**ExitData
);

extern VOID* Global_UtilsHooks_OriginalPointer_Grubx64_GrubEfiStartImage;
extern UINT8 Global_UtilsHooks_BackupBytes_Grubx64_GrubEfiStartImage[sizeof(Global_UtilsHooks_FauxCallHookTemplate)];
extern VOID* Global_UtilsHooks_HookAddress_Grubx64_GrubEfiStartImage;



// grubx64.efi -> grub_verifiers_open()

// Called by GRUB to invoke the registered verifier chain on a file being opened. In a Secure Boot environment, the verifier registered at this point is the shim lock verifier (grub_shim_lock_verifier), injected by shim into GRUB's verifier framework to enforce signature verification of every file GRUB loads (kernel, initrd) against the MOK/UEFI key database. Patching this function bypasses the shim lock verifier entirely, GRUB will open and load files without invoking any signature check, regardless of Secure Boot state.
// We do not install a faux-call hook here. Instead we apply a direct inline patch (mov rax,rdi; ret) that makes the function unconditionally return its first argument, satisfying the verifier contract without performing any actual verification. Because the patch is applied in-place and requires no trampoline, no HookAddress is needed. The typedef below is retained for documentation purposes only.

/*
// grub_verifiers_open(grub_file_t io, enum grub_file_type type)
//   rdi = io   - pointer to the grub_file structure being opened (returned on success)
//   rsi = type - grub_file_type enum value indicating what kind of file is being opened
//   rax        - returns the verifier pointer (io) on success, or NULL/error on failure
typedef
VOID*
(*Global_UtilsHooks_OriginalFunction_Grubx64_GrubVerifiersOpen)(
    IN              VOID                        *Io,
    IN              UINT32                      Type

);
*/

extern VOID* Global_UtilsHooks_OriginalPointer_Grubx64_GrubVerifiersOpen;
extern UINT8 Global_UtilsHooks_BackupBytes_Grubx64_GrubVerifiersOpen[sizeof(Global_UtilsHooks_FauxCallHookTemplate)];

// Inline patch: mov rax,rdi (48 89 F8); ret (C3); nop padding x8
// Overwrites a function prologue to make it unconditionally return its first argument (rdi) without executing any of its original body.
// Currently applied to: grub_verifiers_open
// Can be reused for any function whose success contract is "return first argument unchanged".
static CONST UINT8 Global_UtilsHooks_InlinePatch_ReturnRdi[] = {
    0x48, 0x89, 0xF8,                                       // mov rax, rdi
    0xC3,                                                   // ret
    0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90          // nop * 8 (prologue padding)
};



// --------------------------------------------------------------------------------------------------------------------------------------------
// VMLINUZ
// --------------------------------------------------------------------------------------------------------------------------------------------



// vmlinuz (compressed kernel image) -> zstd_decompress_dctx()

// The main ZSTD decompression function called by the vmlinuz stub to decompress the embedded vmlinux image into memory. We hook this function to intercept the decompressed kernel image before execution is handed off, giving us a window to scan and patch the in-memory vmlinux (module signature bypass, version string branding, etc.).
typedef
UINTN
(*Global_UtilsHooks_OriginalFunction_Vmlinuz_ZstdDecompressDctx)(
	IN              VOID                        *DecompressContext,
	OUT             VOID                        *DestinationBuffer,
	IN              UINTN                       DestinationCapacity,
	IN              CONST VOID                  *SourceBuffer,
	IN              UINTN                       SourceSize
);

extern VOID* Global_UtilsHooks_OriginalPointer_Vmlinuz_ZstdDecompressDctx;
extern UINT8 Global_UtilsHooks_BackupBytes_Vmlinuz_ZstdDecompressDctx[sizeof(Global_UtilsHooks_FauxCallHookTemplate)];
extern VOID* Global_UtilsHooks_HookAddress_Vmlinuz_ZstdDecompressDctx;



// vmlinuz (compressed kernel image) -> __unzstd()

// Higher-level ZSTD wrapper called by the vmlinuz stub before it calls zstd_decompress_dctx internally. We hook this function as an alternative interception point on kernels where the zstd_decompress_dctx symbol is not directly reachable. The hook is a minimal pass-through, it captures the SysV ABI arguments, restores the original prologue, and forwards the call unchanged.
typedef
INT64
(*Global_UtilsHooks_OriginalFunction_Vmlinuz_Unzstd)(
	IN              UINT8                       *InputBuffer,
	IN              INT64                       InputLength,
	IN              INT64                       (*Fill)(VOID*, UINT64),
	IN              INT64                       (*Flush)(VOID*, UINT64),
	IN              UINT64                      OutputBuffer,
	OUT             UINTN                       *OutputLength,
	IN              VOID                        (*ErrorCallback)(CHAR8*)
);

extern VOID* Global_UtilsHooks_OriginalPointer_Vmlinuz_Unzstd;
extern UINT8 Global_UtilsHooks_BackupBytes_Vmlinuz_Unzstd[sizeof(Global_UtilsHooks_FauxCallHookTemplate)];
extern VOID* Global_UtilsHooks_HookAddress_Vmlinuz_Unzstd;



// --------------------------------------------------------------------------------------------------------------------------------------------
// VMLINUX
// --------------------------------------------------------------------------------------------------------------------------------------------



// vmlinux (uncompressed kernel image) -> module_sig_check()

// Called by the kernel module loader to verify the signature of every LKM before it is allowed to load. The function checks the module against the keys in the kernel's trusted keyring and returns 0 on success or a negative errno on failure.
// Patching this function bypasses kernel module signature enforcement entirely, the loader will accept any LKM regardless of whether it carries a valid signature or none at all, even with CONFIG_MODULE_SIG_FORCE enabled.
// We do not install a faux-call hook here. Instead, once the vmlinux image has been decompressed into memory by our ZstdDecompressDctx hook, we locate this function via its byte signature, resolve its entry point by walking backwards to the push rbp prologue, and apply a direct inline patch (xor eax,eax; ret) that makes it unconditionally return 0. Because the patch is applied in-place on the decompressed image and requires no trampoline, no HookAddress is needed. The typedef below is retained for documentation purposes only.

/*
// module_sig_check(struct load_info *info, int flags)
//   rdi = info  - pointer to the load_info structure describing the module being loaded
//   rsi = flags - module loading flags (MODULE_INIT_IGNORE_VERMAGIC, etc.)
//   rax         - returns 0 on success (signature valid), negative errno on failure
typedef
INTN
(*Global_UtilsHooks_OriginalFunction_Vmlinux_ModuleSigCheck)(
    IN      VOID        *Info,
    IN      INT32        Flags
);
*/

extern VOID* Global_UtilsHooks_OriginalPointer_Vmlinux_ModuleSigCheck;
extern UINT8 Global_UtilsHooks_BackupBytes_Vmlinux_ModuleSigCheck[sizeof(Global_UtilsHooks_FauxCallHookTemplate)];



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
