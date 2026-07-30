// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Hooks Asm
**/



#ifndef HOOKS00ASM_H
#define HOOKS00ASM_H



// START -> LIBRARIES -------------------------------------------------------------------------------------------------------------------------
// START -> LIBRARIES -------------------------------------------------------------------------------------------------------------------------



// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Uefi.h
// Root include file for Mde Package UEFI, UEFI_APPLICATION type modules. This is the include file for any module of type UEFI and UEFI_APPLICATION. Uefi modules only use types defined via this include file and can be ported easily to any environment.
#include <Uefi.h>



// --------------------------------------------------------------------------------------------------------------------------------------------
// SysV REGISTER READERS
UINT64 EFIAPI Boot_HooksAsm_AsmReadRdi();
UINT64 EFIAPI Boot_HooksAsm_AsmReadRsi();
UINT64 EFIAPI Boot_HooksAsm_AsmReadRdx();
UINT64 EFIAPI Boot_HooksAsm_AsmReadRcx();
UINT64 EFIAPI Boot_HooksAsm_AsmReadR8();
UINT64 EFIAPI Boot_HooksAsm_AsmReadR9();



// --------------------------------------------------------------------------------------------------------------------------------------------
// SysV CALL STUBS
UINTN
Boot_HooksAsm_CallSysV_Vmlinuz_ZstdDecompressDctx(
	IN      VOID        *DecompressContext,
	OUT     VOID        *DestinationBuffer,
	IN      UINTN        DestinationCapacity,
	IN      CONST VOID  *SourceBuffer,
	IN      UINTN        SourceSize
);
INT64
Boot_HooksAsm_CallSysV_Vmlinuz_Unzstd(
	IN      UINT8       *InputBuffer,
	IN      INT64        InputLength,
	IN      INT64       (*Fill)(VOID*, UINT64),
	IN      INT64       (*Flush)(VOID*, UINT64),
	IN      UINT64       OutputBuffer,
	OUT     UINTN       *OutputLength,
	IN      VOID        (*ErrorCallback)(CHAR8*)
);



#endif // HOOKS00ASM_H



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
