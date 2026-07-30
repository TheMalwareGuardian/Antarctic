// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Hooks Linux Vmlinuz
**/



// START -> GLOBAL VARIABLES ------------------------------------------------------------------------------------------------------------------
// START -> GLOBAL VARIABLES ------------------------------------------------------------------------------------------------------------------



extern UINT8* Global_HooksLinuxVmlinuz_KernelDstBuffer;
extern UINT64 Global_HooksLinuxVmlinuz_KernelDstSize;



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------



/**
	@brief          Minimal pass-through hook for the Linux kernel's unzstd function.
	@details        This function is installed as an inline hook over the unzstd prologue inside the vmlinuz decompression stub. It captures the real SysV ABI arguments from their registers, restores the original prologue bytes to prevent re-entry, and immediately forwards the call to the original unzstd via a SysV-ABI-aware ASM stub. No payload is applied. This hook exists solely as a interception point, the original decompression behaviour is preserved entirely and the return value is forwarded unmodified.


	@param[in]      InputBuffer                 Unused - real value captured from rdi via Boot_HooksAsm_AsmReadRdi().
	@param[in]      InputLength                 Unused - real value captured from rsi via Boot_HooksAsm_AsmReadRsi().
	@param[in]      Fill                        Unused - real value captured from rdx via Boot_HooksAsm_AsmReadRdx().
	@param[in]      Flush                       Unused - real value captured from rcx via Boot_HooksAsm_AsmReadRcx().
	@param[in]      OutputBuffer                Unused - real value captured from r8  via Boot_HooksAsm_AsmReadR8().
	@param[out]     OutputLength                Unused - real value captured from r9  via Boot_HooksAsm_AsmReadR9().
	@param[in]      ErrorCallback               Unused - always forwarded as NULL (direct buffer mode).


	@retval         INT64                       Return value of the original unzstd call, forwarded unmodified.
**/
INT64
Boot_HooksLinuxKernel_Vmlinuz_Unzstd(
	IN              UINT8                       *InputBuffer,
	IN              INT64                       InputLength,
	IN              INT64                       (*Fill)(VOID*, UINT64),
	IN              INT64                       (*Flush)(VOID*, UINT64),
	IN              UINT64                      OutputBuffer,
	OUT             UINTN                       *OutputLength,
	IN              VOID                        (*ErrorCallback)(CHAR8*)
);



/**
	@brief          Hook for the Linux kernel's zstd_decompress_dctx function, invoked during vmlinuz decompression.
	@details        This function is installed as an inline hook over the zstd_decompress_dctx prologue inside the vmlinuz decompression stub. When the stub calls zstd_decompress_dctx to decompress the embedded vmlinux image, execution is redirected here first. Because vmlinuz is a Linux ELF binary and follows the SysV AMD64 ABI, its function arguments are passed in registers (rdi, rsi, rdx, rcx, r8) rather than through the Microsoft x64 ABI stack slots that the UEFI/EDK2 compiler assumes. The real arguments must therefore be captured directly from those registers at the very start of the function body, before any C statement has a chance to clobber them. Once the arguments are saved, the hook: 1. Saves the destination buffer pointer and capacity to globals so they remain accessible after the call returns. 2. Restores the original bytes at the zstd_decompress_dctx prologue to prevent infinite recursion when the original function is invoked. 3. Calls the original zstd_decompress_dctx via a SysV-ABI-aware ASM stub, which correctly places all five arguments back into rdi/rsi/rdx/rcx/r8 before the call. 4. Scans the decompressed vmlinux image for the module_sig_check function using a known byte signature, resolves its function start by walking backwards to the push rbp prologue, and applies an inline patch (xor eax,eax; ret) that makes the function always return 0, effectively bypassing kernel module signature enforcement and enabling unsigned LKM loading. 5. Replaces every occurrence of the "Linux version" string inside the decompressed image with "L3nux version" as a recognisable signature confirming the bootkit payload was applied. The original return value (number of bytes decompressed) is preserved and forwarded to the caller without modification so that the rest of the decompression stub continues normally.


	@param[in]      DecompressContext           Unused - real value captured from rdi via Boot_HooksAsm_AsmReadRdi().
	@param[out]     DestinationBuffer           Unused - real value captured from rsi via Boot_HooksAsm_AsmReadRsi().
	@param[in]      DestinationCapacity         Unused - real value captured from rdx via Boot_HooksAsm_AsmReadRdx().
	@param[in]      SourceBuffer                Unused - real value captured from rcx via Boot_HooksAsm_AsmReadRcx().
	@param[in]      SourceSize                  Unused - real value captured from r8  via Boot_HooksAsm_AsmReadR8().


	@retval         UINTN                       The number of bytes written to the destination buffer, as returned by the original zstd_decompress_dctx. Forwarded unmodified to the caller.
**/
UINTN
Boot_HooksLinuxKernel_Vmlinuz_ZstdDecompressDctx(
	IN              VOID                        *DecompressContext,
	OUT             VOID                        *DestinationBuffer,
	IN              UINTN                       DestinationCapacity,
	IN              CONST VOID                  *SourceBuffer,
	IN              UINTN                       SourceSize
);



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
