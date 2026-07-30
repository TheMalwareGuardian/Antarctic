// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Hooks Linux Grub efi
**/



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------



/**
	@brief          Hook function intercepting grub_efi_start_image to locate and install a trampoline hook over the decompression stub function inside the vmlinuz image before transferring execution to the kernel.
	@details        This function is installed as a trampoline hook over the grub_efi_start_image prologue inside the loaded GRUB image. When GRUB attempts to launch an EFI image, execution is redirected here first. The hook begins by restoring the original bytes at the grub_efi_start_image patch site to prevent infinite recursion when the original is called through its saved pointer. It then performs a full UEFI memory map scan to locate the decompression stub function prologue inside the vmlinuz image currently loaded in memory. Once found, the real function start address is resolved from the pattern match location using Boot_UtilsAddress_FindStartAddressLinux(). A trampoline hook is then written over the resolved function prologue: the original bytes are backed up, the faux call template is copied in, and the absolute address slot inside the template is patched with the address of Boot_HooksLinuxKernel_Vmlinuz_ZstdDecompressDctx. When the decompression stub executes and hits the trampoline, execution will be redirected to the hook, which calls the original decompression function and then scans memory for kernel functions to patch. Finally, the original grub_efi_start_image is invoked through its saved pointer to preserve normal boot flow.


	@param[in]      ImageHandle                 Handle of the EFI image that GRUB is attempting to start.
	@param[out]     ExitDataSize                On return, holds the size in bytes of the ExitData buffer returned by the started image.
	@param[out]     ExitData                    On return, points to a buffer containing the exit data returned by the started image, if any.


	@retval         EFI_SUCCESS                 The image was started successfully and returned EFI_SUCCESS.
	@retval         Other                       Status code returned by the original grub_efi_start_image implementation.
**/
EFI_STATUS
Boot_HooksLinuxGrub_GrubEfiStartImage(
	IN              EFI_HANDLE                  ImageHandle,
	OUT             UINTN                       *ExitDataSize,
	OUT             CHAR16                      **ExitData
);



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
