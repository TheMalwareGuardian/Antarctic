// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Utils Address
**/



// START -> STRUCTURES ------------------------------------------------------------------------------------------------------------------------
// START -> STRUCTURES ------------------------------------------------------------------------------------------------------------------------



#include <Modules/Module1_Boot/Structures/Structures01PortableExecutable.h>



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------



/**
	@brief          Locate the start address of a function in a Linux GRUB (ELF/EFI) binary.
	@details        Unlike Windows PE images (which provide unwind/exception tables to locate function boundaries), Linux GRUB binaries (ELF/EFI) compiled with CET (Control-flow Enforcement Technology) use the endbr64 instruction at the entry point of each function. The endbr64 instruction (opcode: F3 0F 1E FA) is emitted by compilers to support Intel CET's Indirect Branch Tracking (IBT). It acts as a marker that must appear at the beginning of every valid function entry point, so that indirect calls/jumps can only target legitimate entries. This function scans backwards in memory from a known address inside a function until it finds the nearest endbr64 marker. The address of that marker is returned as the function's start address. A safety limit is imposed to avoid scanning arbitrarily large regions or crossing outside the code section.


	@param[in]      ImageBase                   The base address of the PE image.
	@param[in]      NtHeaders                   A pointer to the NT Headers of the PE image (unused for Linux/GRUB, kept for compatibility).
	@param[in]      AddressInFunction           An address somewhere inside the function whose start is to be located.


	@retval         UINT8*                      Returns a pointer to the start address of the function, or NULL if the function start address could not be determined.
**/
UINT8*
Boot_UtilsAddress_FindStartAddressLinux(
	IN              CONST UINT8*                ImageBase,
	IN              PEFI_IMAGE_NT_HEADERS       NtHeaders,
	IN              CONST UINT8*                AddressInFunction
);



/**
	@brief          Locate the start address of a function in a Linux kernel (ELF) binary.
	@details        In Linux kernel code (ELF, non-CET), functions usually start with the instruction `push rbp` (0x55). Another common case is a `call` instruction (`E8 xx xx xx xx`) whose target immediately begins with `push rbp` (0x55). This function scans backwards from a given address until it finds either a standalone `push rbp` or a `call` followed by `push rbp`.


	@param[in]      ImageBase          Base address of the ELF image in memory.
	@param[in]      AddressInFunction  Pointer somewhere inside the function.


	@retval         UINT8*             Pointer to the function start (prologue), or NULL if not found.
**/
UINT8*
Boot_UtilsAddress_FindStartAddressLinuxKernel(
	IN CONST        UINT8              *ImageBase,
	IN CONST        UINT8              *AddressInFunction
);



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
