## Proposal

### Session Title

Breaking Linux Boot Trust: A UEFI Bootkit Across Shim, GRUB, and the Kernel

---

### Track

Malware

---

### Secondary

Reverse Engineering

---

### Format

40-Minute Briefings

---

### Abstract

The Linux boot chain is built on a layered trust model where each component - from UEFI firmware through Shim, GRUB, and the kernel - verifies the next before passing control. Secure Boot, measured boot, and signature enforcement are designed to ensure that only authorized code executes before the operating system starts. However, the security of this model depends entirely on the integrity of every stage, and weaknesses at any point can subvert the entire trust foundation.

While UEFI bootkits targeting Windows have been publicly documented and studied for years, the Linux boot chain has received significantly less attention from an offensive research perspective. Despite recent indicators that firmware-level threats against Linux are emerging, there is still no complete, publicly available UEFI bootkit implementation that can be studied and reproduced end to end.

This research presents a fully functional UEFI bootkit for Linux capable of hooking and modifying every stage of the boot chain in memory, from Shim through GRUB to the compressed kernel, enabling unsigned kernel code to execute on fully updated systems with Secure Boot enabled. We walk through the complete infection chain, demonstrating how each trust boundary is identified, targeted, and subverted through specific hooking and patching techniques at the firmware level.

The talk covers the reverse engineering process required to understand the internal structures of each boot component, the specific techniques used to intercept and modify execution flow at each stage, how kernel integrity mechanisms are bypassed before the operating system initializes, and how the bootkit enables the deployment of kernel-level rootkits for post-compromise persistence. All source code, reverse engineering notes, and multiple Linux kernel rootkits will be publicly released, providing the security community with a complete framework to study, reproduce, and defend against firmware-level threats targeting Linux.

---

### Audience Takeaways

- Understand how the Linux UEFI boot chain works internally, including the trust relationships between Shim, GRUB, and the kernel, and where the security-critical boundaries exist that can be targeted at the firmware level.
- Learn the specific reverse engineering and hooking techniques required to intercept and modify each stage of the Linux boot chain from UEFI, including how Secure Boot verification, kernel signature enforcement, and integrity mechanisms can be subverted in memory before the operating system initializes.
- Gain access to a complete, publicly released bootkit framework with full source code, kernel rootkits, and documentation, enabling security teams to reproduce firmware-level attacks against Linux systems for threat emulation, red team operations, and the development of detection and monitoring capabilities.

---

### Presentation Outline

1. The Linux Boot Chain as an Attack Surface (5 min)

We begin by examining why UEFI firmware-level threats against Linux have remained largely unexplored compared to Windows, and why the Linux boot chain presents unique opportunities and challenges for firmware-level compromise.

Topics covered:
- Current state of Linux UEFI bootkit research.
- Why Linux bootkits have lagged behind Windows.
- The Linux boot trust model: UEFI, Shim, GRUB, kernel.
- What an attacker gains by compromising Linux at the firmware level.

2. Reverse Engineering the Linux Boot Chain (8 min)

Before building a bootkit, every component in the chain must be understood at a binary level. This section covers the reverse engineering process required to identify hookable structures, patchable verification routines, and exploitable trust transitions across Shim, GRUB, and the kernel.

Topics covered:
- Reverse engineering Shim: signature verification, MOK handling, handoff to GRUB.
- Reverse engineering GRUB: module loading, kernel verification, boot parameter handling.
- Reverse engineering the Linux kernel loading process: EFI stub, decompression, early initialization.
- Identifying the specific functions, structures, and execution flows targeted by the bootkit.

3. Building the Bootkit: Hooking Every Stage (17 min)

This is the core technical section. We walk through the development of the bootkit, demonstrating how each stage of the boot chain is intercepted and modified in memory from UEFI.

Topics covered:
- UEFI Boot Services hooking to intercept Shim loading.
- Shim hooking: bypassing Secure Boot signature verification.
- GRUB hooking: intercepting kernel loading and verification.
- Kernel patching: modifying the compressed kernel in memory before decompression.
- Bypassing kernel integrity mechanisms to enable unsigned code execution.
- Deploying kernel rootkits through the bootkit chain.
- Maintaining stealth: operating entirely in memory without modifying files on disk.

Demo: Complete bootkit infection chain demonstrated live, showing each hooking stage from UEFI through Shim, GRUB, and the kernel, resulting in a fully compromised Linux system with a deployed kernel rootkit.

4. Kernel Rootkits for Post-Compromise Persistence (7 min)

Once the bootkit enables unsigned kernel code execution, the next step is deploying kernel-level capabilities. This section covers the Linux kernel rootkits developed as part of this research.

Topics covered:
- LKM rootkit techniques: syscall hooking, process hiding, file hiding, network hiding.
- eBPF-based rootkit techniques: leveraging eBPF for stealthy kernel-level operations.
- How the bootkit loads and initializes rootkits during the boot process.
- Comparison with Windows kernel rootkit techniques from our previous research.

Demo: Deployed rootkits demonstrated on a live system, showing kernel-level capabilities enabled through the bootkit chain.

6. Defensive Implications and Detection Opportunities (3 min)

Topics covered:
- Where and how firmware-level compromise of Linux can be detected.
- Limitations of current Linux boot integrity monitoring.
- Recommendations for defenders and platform security teams.

---

### Problem Statement

UEFI bootkits targeting Windows have been publicly documented and analyzed for years, with frameworks such as BlackLotus, ESPecter, and FinSpy demonstrating real-world firmware-level persistence. In contrast, the Linux boot chain has received significantly less attention from an offensive research perspective. Despite recent indicators that firmware-level threats against Linux are beginning to emerge, there is currently no complete, publicly available Linux UEFI bootkit that can be studied, reproduced, and used to understand how firmware-level compromise works end to end on Linux systems.

This gap has direct consequences. Offensive teams lack the tooling to realistically emulate APT-level firmware threats against Linux infrastructure. Defensive teams lack the visibility and understanding needed to detect and respond to boot chain compromise on Linux. And the security community lacks a reference implementation to study how each trust boundary in the Linux boot chain can be subverted.

This research addresses that gap by presenting the development and full public release of a complete Linux UEFI bootkit framework, together with kernel rootkits and the reverse engineering research required to understand the entire attack chain.

---

### Research Novelty

The novelty of this research lies in the development and public release of the first complete, fully functional UEFI bootkit framework for Linux.

---

### Prior Release & New Material

Yes.

The Linux UEFI bootkit will be discussed in an episode of the Off By One Security podcast on July 31, 2026, and an earlier version of the boot chain research will be presented at BSides Las Vegas on August 4, 2026.

The podcast episode focused on presenting the bootkit architecture and its capabilities at a high level. The BSides Las Vegas presentation covered UEFI exploitation techniques across Windows and Linux but did not focus specifically on the Linux bootkit development process.

This Black Hat Europe submission significantly expands the research by providing the complete technical depth of the bootkit development process, detailed reverse engineering of every boot chain component, the specific hooking and patching techniques used at each stage, the kernel rootkit development and deployment methodology, and the full public release of all source code and documentation. Approximately 50% of the material in this submission is new and has not been presented elsewhere.
Has any portion of this content been previously published or presented? (Yes / No) If yes, provide URLs, explain what is different in this submission, and estimate the percentage of new material.

---

### Plans to Publish Elsewhere

No.

The complete technical depth of the bootkit development process, the detailed reverse engineering of each boot chain stage, and the kernel rootkit deployment methodology presented in this submission have not been published elsewhere and will remain exclusive to Black Hat Europe until presentation.

---

### New Vulnerabilities

No.

This research does not disclose any new vulnerabilities. Although our research has identified previously unknown vulnerabilities and some coordinated disclosure processes are currently underway, this presentation is not centered on any specific vulnerability or CVE.

---

### Disclosure Status (if applicable)

N/A

---

### New Tools

Yes.

The following will be released as open-source alongside the presentation:

Antarctic: a complete Linux UEFI bootkit framework with full source code and build environment.

Multiple Linux kernel rootkits (LKM-based and eBPF-based) designed for deployment through the bootkit chain.

---

### Demo Plans

Yes.

The session includes two major live demonstrations:

Demo 1 - Complete Bootkit Infection Chain (during "Building the Bootkit: Hooking Every Stage" section): Starting from a clean Linux system with Secure Boot enabled, the bootkit is deployed live. The audience sees each hooking stage in real time - UEFI Boot Services interception, Shim signature verification bypass, GRUB kernel loading interception, in-memory kernel patching - culminating in a fully compromised system where unsigned kernel code executes successfully.

Demo 2 - Kernel Rootkit Deployment (during "Kernel Rootkits for Post-Compromise Persistence" section): On the compromised system from Demo 1, kernel rootkits are loaded through the bootkit chain. The audience sees kernel-level capabilities in action: process hiding, file hiding, network hiding, and other post-compromise techniques operating on the live system.

---

## Speakers

### Speaker Information

Speaker: Alejandro Vazquez Vazquez

Speaking experience:

- La Villa Hacker at DEF CON 34 (2026, Spanish)
	- Presented "Bootkits Forever: Emulando APTs Modernos desde UEFI hasta el Kernel", demonstrating how UEFI bootkits can emulate modern APT techniques by compromising Windows before operating system initialization and deploying kernel-mode capabilities.
	- (Recording not yet available)

- BSides Las Vegas (2026, English)
	- Presented "Breaking the Modern Boot Chain on Windows and Linux: Exploiting UEFI Internals", demonstrating how vulnerabilities in trusted UEFI components can be transformed into practical exploitation primitives to compromise the Windows and Linux boot chain through firmware-level attacks.
	- (Recording not yet available)

- Off By One Security Podcast (2026, English)
	- Speaker in the episode "Building the First Public Linux UEFI Bootkit Framework", presenting the first public Linux UEFI bootkit framework, its architecture, exploitation workflow, and adversary emulation capabilities.
	- (Recording not yet available)

- DEF CON Group DCG518 (2026, English)
	- Delivered the talk "The Path That Leads to Your First CVE", focused on vulnerability research methodology and the process of discovering and reporting vulnerabilities.
	- (No public recording available)

- RootedCON Madrid (2026, Spanish)
	- Presented "Bootkits Forever: Replicating APT Techniques in Red Team Exercises". Included a live demonstration showing how a bootkit can be installed and used to execute a ransomware-style payload during the boot process while bypassing EDR protections.
	- (RootedCON no longer publishes all conference recordings)

- DEF CON 33 (2025, English)
	- Presented "Infecting the Boot to Own the Kernel: Bootkits and Rootkits Development". The talk covered the development of a UEFI bootkit and a Windows kernel-mode rootkit, demonstrating the full infection chain from firmware to kernel.
	- (https://www.youtube.com/watch?v=iS0XJVyxA3M)

- Off By One Security Podcast (2025, English)
	- Speaker in the episode "Emulating APTs: Building and Deploying Bootkits & Rootkits"
	- (https://www.youtube.com/watch?v=8Uw6Tq4rw2s)

- Off By One Security Podcast (2025, English)
	- Speaker in the episode "UEFI Bootkits and Kernel-Mode Rootkits Development"
	- (https://www.youtube.com/watch?v=oa2i7JsGOHo)

- RootedCON Madrid (2025, Spanish)
	- Presented a session on Windows kernel-mode rootkits, covering stealth techniques, DKOM, keylogging, and kernel-level communication.
	- (https://youtu.be/W7jj1e30ADU)

- RootedCON Madrid (2024, Spanish)
	- Presented a talk on UEFI bootkits, explaining how firmware-level malware works and how boot components can be modified before the operating system starts.
	- (https://youtu.be/NfhVqgiJSs4)

- ViCONgal (2024, Spanish)
	- Presented research on UEFI malware and early-boot persistence techniques.
	- (https://youtu.be/cDqh6LMlja4)

- CyberSecurity Day / CiberEmprende (2024, Spanish)
	- Conferences organized by the university where I teach cybersecurity, covering malware analysis, exploit development, and offensive security techniques.

---

### Video Sample

DEFCON 33 (https://www.youtube.com/watch?v=iS0XJVyxA3M)

Off By One Security Podcast (https://www.youtube.com/watch?v=8Uw6Tq4rw2s, https://www.youtube.com/watch?v=oa2i7JsGOHo)

---

### Company/Employer Affiliation

No

---

### Supporting Materials (optional)

-

---

### Publication Timing

Yes

---

### Message to the Review Board (optional)

Last year, we publicly released a complete UEFI bootkit framework for Windows at DEF CON 33, including full source code and a working chain from firmware to kernel rootkit deployment. Over the past year, we have seen that work adopted by security teams studying firmware-level threats, reproducing attacks in controlled environments, and developing detection capabilities. That experience confirmed that sharing real, reproducible implementations changes how this type of research is understood and defended against.

This submission is the continuation of that effort. While recent research has shown that firmware-level threats against Linux are beginning to emerge, there is still no complete, publicly available bootkit that covers the full chain from UEFI through Shim, GRUB, and the kernel. By building and releasing this framework, together with kernel rootkits and full documentation, we aim to provide the security community with the same level of visibility into Linux boot chain threats that our Windows research provided last year.

We believe Black Hat Europe is the right venue for this release because the audience combines the technical depth to evaluate the research with the operational perspective to understand its defensive implications.

---

### Support & Accessibility Requests (optional)

N/A

---

### Hands‑On Education (optional)

Yes.

I would be happy to provide a hands-on walkthrough covering the reverse engineering of each Linux boot chain component, the hooking techniques used at each stage, and the deployment of kernel rootkits through the bootkit chain.
