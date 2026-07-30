// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Hooks Boot
**/



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------



/**
	@brief          Apply a custom patch to a bootloader function.
	@details        This generic routine searches for a given byte pattern in the code section of a bootloader image, finds the start address of the function, saves its original bytes, and places a faux call template to redirect execution to a custom hook.


	@param[in]      ImageBase                   A pointer to the base address of the loaded image.
	@param[in]      ImageSize                   The size, in bytes, of the loaded image.
	@param[in]      Pattern                     A pointer to the pattern bytes to search.
	@param[in]      PatternSize                 The size of the pattern.
	@param[out]     OriginalPointer             A pointer to receive the located function address.
	@param[out]     BackupBytes                 A buffer to store backup of original function bytes.
	@param[in]      HookFunction                A pointer to the custom hook function.


	@retval         EFI_SUCCESS                 The patch was successfully applied.
	@retval         EFI_NOT_FOUND               The necessary functions were not found.
	@retval         other                       An error occurred during the patching process.
**/
EFI_STATUS
Boot_HooksBoot_PatchBootloader(
	IN              VOID                        *ImageBase,
	IN              UINTN                       ImageSize,
	IN              CONST UINT8                 *Pattern,
	IN              UINTN                       PatternSize,
	OUT             VOID                        **OriginalPointer,
	OUT             UINT8                       *BackupBytes,
	IN              VOID                        *HookFunction
);



/**
	@brief          Apply an inline patch to a bootloader function.
	@details        This routine searches for a given byte pattern in the code section of a bootloader image, resolves the start address of the containing function, backs up its original bytes, and overwrites the prologue with a caller-supplied inline patch. Unlike Boot_HooksBoot_PatchBootloader, no hook function pointer is installed. Instead the function is patched in-place with a fixed byte sequence provided by the caller that alters its behaviour directly. This makes the routine fully generic, any inline patch can be applied to any bootloader function without modifying this code. Example usage: patching grub_verifiers_open with mov rax,rdi; ret so that the function always returns its first argument, satisfying the GRUB verifier contract without performing any actual verification.


	@param[in]      ImageBase                   A pointer to the base address of the loaded image.
	@param[in]      ImageSize                   The size, in bytes, of the loaded image.
	@param[in]      Pattern                     A pointer to the pattern bytes to search.
	@param[in]      PatternSize                 The size of the pattern.
	@param[out]     OriginalPointer             A pointer to receive the located function address.
	@param[out]     BackupBytes                 A buffer to store backup of original function bytes.
	@param[in]      InlinePatch                 A pointer to the byte sequence to write at the function prologue.
	@param[in]      InlinePatchSize             The size, in bytes, of the inline patch.


	@retval         EFI_SUCCESS                 The inline patch was successfully applied.
	@retval         EFI_NOT_FOUND               The necessary functions were not found.
	@retval         EFI_LOAD_ERROR              The NT headers of the image could not be parsed.
	@retval         other                       An error occurred during the patching process.
**/
EFI_STATUS
Boot_HooksBoot_PatchBootloaderInline(
	IN              VOID                        *ImageBase,
	IN              UINTN                       ImageSize,
	IN              CONST UINT8                 *Pattern,
	IN              UINTN                       PatternSize,
	OUT             VOID                        **OriginalPointer,
	OUT             UINT8                       *BackupBytes,
	IN              CONST UINT8                 *InlinePatch,
	IN              UINTN                       InlinePatchSize
);



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
