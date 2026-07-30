// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Hooks Linux Vmlinux
**/



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------


/**
	@brief          ASM stub that unconditionally returns 0, used to replace module_sig_check.
	@details        This function is implemented in MASM. It is not installed as a faux-call trampoline hook, instead, its address is never directly written into the kernel. Rather, the inline patch applied to module_sig_check (xor eax,eax; ret) replicates its behaviour directly in-place on the decompressed vmlinux image. The stub is declared here to make its address available to the C linker in case a future implementation needs to reference it (e.g. for a faux-call style hook on module_sig_check instead of an inline patch). It is currently unused at runtime. Called from kernel Linux code with SysV AMD64 ABI: rdi = info (struct load_info*, module being loaded), rsi = flags (module loading flags). Returns 0 in rax, which the kernel module loader interprets as a valid signature, allowing the LKM to proceed regardless of whether it is signed or not.


	@param[in]      Hdr                         Ignored. struct load_info* passed in rdi by the kernel.
	@param[in]      LoadInfo                    Ignored. Module loading flags passed in rsi by the kernel.


	@retval         INTN                        Always returns 0 - signature check bypassed.
**/
INTN
Boot_HooksAsm_HooksLinuxKernel_Vmlinux_ModuleSigCheck(
	IN      VOID        *Hdr,
	IN      VOID        *LoadInfo
);



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
