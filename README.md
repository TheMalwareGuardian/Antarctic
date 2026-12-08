
# ***🏴‍☠️ Antarctic: First Open-Source UEFI Bootkit for Linux***

![First Ever Public Linux UEFI Bootkit](https://img.shields.io/badge/🔥%20First%20Ever%20Public-Linux%20UEFI%20Bootkit-critical?style=for-the-badge&logo=linux)
![Black Hat Europe 2026](https://img.shields.io/badge/Black%20Hat%20Europe%202026-Briefings-black?style=for-the-badge&logo=linux)



<p align="center">
	<img src="Images/Logos/Antarctic_Is_Here_0.png">
</p>



<p align="center">
	<i>
		Antarctic is an open-source Linux UEFI bootkit research project exploring the relationship between UEFI firmware, Shim, GRUB, and the Linux kernel. Following the presentation of Abyss at DEF CON 33, Antarctic takes our research beyond Windows and into the internals of the Linux boot process. Featured at Black Hat Europe 2026.
	</i>
</p>



---
---
---



## ***📑 Table of Contents***

* [What is Antarctic?](#WhatIsAntarctic)
* [Antarctic in Action](#AntarcticInAction)
* [Understanding the Linux Boot Chain](#LinuxBootChain)
* [Antarctic: Boot Chain Modifications](#AntarcticBootChain)

---

* [From Abyss to Antarctic](#FromAbyssToAntarctic)
* [Cybersecurity Conferences & Public Appearances](#CybersecurityConferences)

---

* [Related Research Projects](#RelatedProjects)
* [Awesome Resources](#Resources)
* [Contact](#Contact)



---
---
---



<div id='WhatIsAntarctic'/>

## ***🐧 What is Antarctic?***

When we presented Abyss and Benthic at DEF CON 33 in August 2025, we had already spent years studying how Windows boots, how its kernel works, and what happens when the integrity of the boot process can no longer be trusted.

But there was another side of the story that we wanted to explore.

***What does the same problem look like on Linux?***

That question eventually became Antarctic.

Although both Windows and Linux can boot through UEFI, what happens between the firmware and the operating system is considerably different. Linux introduces its own bootloaders, executable formats, kernel initialization mechanisms, and security boundaries.

For us, Antarctic was an opportunity to start exploring those differences, reverse engineer unfamiliar components, and understand how everything fits together.

The project brings together several areas of low-level security research:

- UEFI firmware and pre-OS execution environments.
- Shim and the Linux Secure Boot ecosystem.
- GRUB internals and bootloader architecture.
- Compressed and uncompressed Linux kernel images.
- Boot-chain integrity and trust relationships.
- Linux kernel security and Loadable Kernel Modules (LKMs).
- Bootkit and rootkit research.

Antarctic is also closely related to Gillyweed, our Linux kernel-mode rootkit research project, in much the same way that Abyss is related to Benthic on Windows.

Beyond the bootkit itself, what interests us most is understanding the relationship between all these components and the security assumptions that connect them.

***How much can we trust an operating system if we cannot trust the process that brought it to life?***



<p align="center">
	<img src="Images/Logos/The_Only_One.png">
</p>



---
---
---



<div id='AntarcticInAction'/>

## ***🎥 Antarctic in Action***

Before diving into the technical details, let's take a look at Antarctic in action.

Throughout the development of Antarctic and Gillyweed, we recorded several demonstrations covering different parts of our research, from the development environment to the Linux boot process and kernel internals.

Some of these recordings were prepared specifically for Black Hat Europe 2026, while others come from earlier stages of the research.

We have included both the final demonstrations and the original recordings for anyone interested in exploring the project in more detail.



### ***🎩 Black Hat Europe 2026 - Official Demonstrations***

- ***🛠️ Demo 1 - Development and Research Environment***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/Demo1_Environment.gif" width="100%">
</p>

- ***🐙 Demo 2 - Antarctic UEFI Bootkit***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/Demo2_Bootkit.gif" width="100%">
</p>

- ***🐧 Demo 3 - Gillyweed Linux Kernel Rootkit***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/Demo3_Rootkit.gif" width="100%">
</p>

- ***🧬 Demo 4 - Firmware-to-Kernel Security Research***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/Demo4_Infection.gif" width="100%">
</p>



---



### ***🔬 Additional Demonstrations & Alternative Versions***

While preparing the briefing, we recorded several alternative versions of the demonstrations.

Rather than leaving them on our computers, we thought it would be interesting to share them here as well.

- ***Antarctic - Alternative Bootkit Demonstration***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/Demo2_Edit_Bootkit.gif" width="100%">
</p>

- ***Antarctic & Gillyweed - Combined Demonstration***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/Demo2_Edit_Bootkit_Rootkit.gif" width="100%">
</p>

- ***Antarctic - Standalone Demonstration***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/Demo2_Only_Bootkit.gif" width="100%">
</p>

- ***Gillyweed - Standalone Demonstration***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/Demo3_Only_Rootkit.gif" width="100%">
</p>

- ***Firmware-to-Kernel Demonstration - Full Screen***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/Demo4_Infection_NoZoom.gif" width="100%">
</p>



---



### ***📂 Original Research Recordings***

Not everything we recorded ended up in the final presentation.

The following recordings come from different stages of the research and development process.

<details>
	<summary><b>🎥 Expand all original research recordings</b></summary>

<br>

<b>RAW_Demo_UEFI_Environment</b>

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/RAW_Demo_UEFI_Environment.gif" width="100%">
</p>

<b>RAW_Demo_Infection_Loader_Bootkit_LKM</b>

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/RAW_Demo_Infection_Loader_Bootkit_LKM.gif" width="100%">
</p>

<b>RAW_Demo_Infection_Loader_Bootkit_Rootkit_Control</b>

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/RAW_Demo_Infection_Loader_Bootkit_Rootkit_Control.gif" width="100%">
</p>

<b>RAW_Demo_Infection_Shell_Bootkit_LKM</b>

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/RAW_Demo_Infection_Shell_Bootkit_LKM.gif" width="100%">
</p>

<b>RAW_Infection_Loader_Bootkit</b>

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/RAW_Infection_Loader_Bootkit.gif" width="100%">
</p>

<b>RAW_Infection_Loader_Bootkit_LKM</b>

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/RAW_Infection_Loader_Bootkit_LKM.gif" width="100%">
</p>

<b>RAW_Infection_Shell_Rootkit_Manual</b>

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/RAW_Infection_Shell_Rootkit_Manual.gif" width="100%">
</p>

<b>RAW_Rootkit_Control_Simple</b>

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/RAW_Rootkit_Control_Simple.gif" width="100%">
</p>

</details>



---



### ***🎙️ Black Hat Europe 2026 - Speaker Spotlight***

A short introduction to Antarctic, the motivation behind the project, and what we wanted to share with the security community through our Black Hat Europe 2026 briefing.

***Breaking Linux Boot Trust: A UEFI Bootkit Across Shim, GRUB, and the Kernel.***

<p align="center">
	<img src="Cybersecurity Conferences/BlackHat Europe 2026/Presentation/Demos/SpeakerSpotlight_AlejandroVazquez.gif" width="100%">
</p>



---
---
---



<div id='LinuxBootChain'/>

## ***🧬 Understanding the Linux Boot Chain***

One of the first things we had to do when we started working on Antarctic was to understand how Linux actually boots.

Coming from Windows bootkit research, some concepts were already familiar to us. Others were completely different.

In a typical Linux system using UEFI, Shim, and GRUB, the boot process can be represented as follows:

```text
            UEFI Firmware
                  |
                  v
                 Shim
                  |
                  v
                 GRUB
                  |
                  v
            Linux Kernel
                  |
                  v
              User Space
```

Each of these components has its own responsibilities and security mechanisms.

- **UEFI Firmware:** Provides the initial execution environment and firmware-level image authentication mechanisms.
- **Shim:** Acts as an intermediary within the Linux Secure Boot ecosystem.
- **GRUB:** Provides the bootloader environment responsible for preparing and loading the operating system.
- **Linux Kernel:** Initializes the operating system and establishes its runtime security mechanisms.
- **User Space:** Provides the execution environment for applications and system services.

Secure Boot is designed to establish trust throughout the early boot process. However, that trust depends on more than cryptographic signatures.

It also depends on the integrity of the components involved, the correctness of their implementations, and the assumptions that each component makes about the previous one.

This is why we believe that firmware security, bootloader security, and kernel security should not be studied independently.

***They are different layers of the same problem.***



---
---
---



<div id='AntarcticBootChain'/>

## ***🐙 Antarctic: Boot Chain Modifications***

Once we understood the Linux boot process, the next step was to take a closer look at the individual components and their internal functions.

Unlike Abyss, which deals with the Windows Boot Manager and Windows OS Loader, Antarctic works with a different collection of binaries, execution environments, calling conventions, and kernel image formats.

Throughout the development of Antarctic, we explored two different approaches to modifying existing code:

- ***Hooking:*** Redirecting the execution flow of an existing function.
- ***Inline Patching:*** Modifying existing machine instructions directly.

The following sections provide an overview of the components and functions involved in Antarctic's research.



### ***🧩 UEFI - Boot Services***

Our research begins in the UEFI execution environment, where EFI applications are loaded and executed before the operating system takes control.

The function involved at this stage is:

- `gBS->LoadImage()` - **Hooked**

This part of the project focuses on EFI image loading and the relationship between UEFI Boot Services and the subsequent components of the Linux boot chain.



### ***🪝 GRUB - grubx64.efi***

GRUB was one of the most interesting components to explore when moving from Windows to Linux.

Its internal architecture, EFI image handling, and verification framework introduce several research questions that are different from those we encountered while developing Abyss.

The functions involved at this stage are:

- `grub_efi_start_image()` - **Hooked**
- `grub_verifiers_open()` - **Patched**

These functions belong to two important areas of GRUB's architecture: EFI image execution and file verification.



### ***📦 VMLINUZ - Compressed Linux Kernel***

One of the most interesting differences between the Windows and Linux boot ecosystems is the compressed Linux kernel image.

The `vmlinuz` image contains the compressed kernel together with the code responsible for preparing and decompressing it during early boot.

For Antarctic, this meant that understanding the Linux kernel itself was not enough. We also needed to understand its compressed representation and the decompression process.

Our research covers the following Zstandard (ZSTD) functions:

- `zstd_decompress_dctx()` - **Hooked**
- `__unzstd()` - **Hooked**

This part of the research focuses on the transition between the compressed kernel image and the uncompressed kernel in memory.

The distinction between `vmlinuz` and `vmlinux` is particularly important when studying Linux boot internals.



### ***🐧 VMLINUX - Uncompressed Linux Kernel***

The final stage of our research focuses on the uncompressed Linux kernel.

At this point, we move away from firmware and bootloader internals and begin examining the security mechanisms implemented by the operating system itself.

The function involved at this stage is:

- `module_sig_check()` - **Patched**

This function belongs to the Linux kernel module signature verification mechanism.

This is also where Antarctic's research connects with Gillyweed, our Linux kernel-mode rootkit project based on Loadable Kernel Modules (LKMs).



---



### ***🧬 Boot Chain Research Overview***

The following table summarizes the different components covered throughout Antarctic's development.

| Component | Binary / Image | Research Area |
|:---|:---|:---|
| UEFI | Firmware | EFI Image Loading |
| Shim | `shimx64.efi` | Secure Boot Trust |
| GRUB | `grubx64.efi` | Execution Flow & File Verification |
| VMLINUZ | `vmlinuz` | Kernel Decompression |
| VMLINUX | `vmlinux` | Kernel Module Integrity |

Working across these different components has been one of the most interesting aspects of developing Antarctic.

Each introduces its own technical challenges, but none of them exists in isolation.

Understanding how they interact is just as important as understanding their individual implementations.

***From UEFI firmware to the Linux kernel.***



---
---
---



<div id='FromAbyssToAntarctic'/>

## ***🐙 From Abyss to Antarctic***

Antarctic did not start from scratch.

Much of the motivation behind this project comes from the work we had already done while developing Abyss and Benthic for Windows.

When we presented those projects at DEF CON 33, we already knew that we wanted to explore the Linux ecosystem as well.

Not because we wanted to simply recreate Abyss on another operating system, but because we wanted to understand the differences between the two platforms and the new research opportunities that Linux could offer.

Over time, what started as research into Windows bootkits and rootkits has grown into a collection of projects covering firmware, bootloaders, operating system kernels, and vulnerability research.

| Research Area | Windows | Linux |
|:---|:---|:---|
| UEFI Bootkit Research | [Abyss](https://github.com/TheMalwareGuardian/Abyss) | [Antarctic](https://github.com/TheMalwareGuardian/Antarctic) |
| Kernel Rootkit Research | [Benthic](https://github.com/TheMalwareGuardian/Benthic) | [Gillyweed](https://github.com/TheMalwareGuardian/Gillyweed) |
| eBPF Security Research | - | [Liminalis](https://github.com/TheMalwareGuardian/Liminalis) |
| Firmware Vulnerability Research | [Behemoth](https://github.com/TheMalwareGuardian/Behemoth) | [Behemoth](https://github.com/TheMalwareGuardian/Behemoth) |

Each project has its own purpose, but they all come from the same curiosity about what happens beneath the operating system.

And there is still a lot left to explore.



---
---
---



<div id='CybersecurityConferences'/>

## ***🎤 Cybersecurity Conferences & Public Appearances***

One of the things we enjoy most about working on these projects is being able to share what we learn with the security community.

Antarctic has been part of several public discussions and presentations, from its first public appearance on Off By One Security to its official conference presentation at Black Hat Europe 2026.

📁 Conference materials, presentations, demonstrations, and accompanying resources can be found in the [Cybersecurity Conferences](Cybersecurity%20Conferences) directory of this repository.



### ***🎩 Black Hat Europe 2026 - London, United Kingdom***

***🐧 Breaking Linux Boot Trust: A UEFI Bootkit Across Shim, GRUB, and the Kernel***

Black Hat Europe 2026 marks the official conference presentation of Antarctic.

After presenting our Windows bootkit and rootkit research at DEF CON 33, we wanted to dedicate an entire briefing to the Linux side of the story.

In this presentation, we bring together the research behind Antarctic and Gillyweed, exploring the internals of the Linux boot process and the relationship between UEFI firmware, Shim, GRUB, and the Linux kernel.

The briefing is also an opportunity to share some of the technical challenges we encountered throughout the development of these projects.

- ***Conference:*** Black Hat Europe 2026
- ***Location:*** London, United Kingdom
- ***Track:*** Briefings
- ***Format:*** On-Demand
- ***Date:*** December 10, 2026

📌 [Black Hat Europe 2026 - Breaking Linux Boot Trust: A UEFI Bootkit Across Shim, GRUB, and the Kernel](https://blackhat.com/europe/briefings/schedule/#breaking-linux-boot-trust-a-uefi-bootkit-across-shim-grub-and-the-kernel-57237)

<!--
<p align="center">
	<a href="https://www.youtube.com/watch?v=BLACKHAT_VIDEO_ID">
		<img src="https://img.youtube.com/vi/BLACKHAT_VIDEO_ID/maxresdefault.jpg" width="100%" alt="Black Hat Europe 2026 Presentation">
	</a>
	<br>
	<em>
		<a href="https://www.youtube.com/watch?v=BLACKHAT_VIDEO_ID">Watch the full Black Hat Europe 2026 presentation on YouTube</a>
	</em>
</p>
-->



---



### ***🎲 BSides Las Vegas 2026 - Las Vegas, United States***

**Breaking the Modern Boot Chain on Windows and Linux: Exploiting UEFI Internals**

While Antarctic focuses on Linux bootkit development, understanding how the trust placed in the boot chain can be broken is an equally important part of the research behind the project.

At BSides Las Vegas 2026, we took a broader approach, exploring real-world vulnerabilities in trusted UEFI components and their security implications for both Windows and Linux systems.

The presentation covered the reverse engineering of signed EFI binaries, the exploitation of vulnerabilities in trusted boot components, and the limitations of security mechanisms such as Secure Boot and Linux kernel lockdown.

Alongside this presentation, we also published several technical research papers covering different aspects of UEFI vulnerability research and boot chain security. Some of these publications provide important technical background for understanding the research behind Antarctic.

Although this talk was not exclusively dedicated to Antarctic, we have included it here because it explores the other side of the story: understanding the vulnerabilities and trust boundaries that make bootkit research relevant in the first place.

- **Conference:** BSides Las Vegas 2026
- **Location:** Las Vegas, Nevada, United States
- **Date:** August 4, 2026

<p align="center">
	<a href="https://www.youtube.com/live/tzdVnYZYvcM?t=25820s">
		<img src="https://img.youtube.com/vi/tzdVnYZYvcM/maxresdefault.jpg" width="100%" alt="BSides Las Vegas 2026 Presentation">
	</a>
	<br>
	<em>
		<a href="https://www.youtube.com/live/tzdVnYZYvcM?t=25820s">Watch the full BSides Las Vegas 2026 presentation on YouTube</a>
	</em>
</p>



---



### ***🎙️ Off By One Security - July 31, 2026***

***The First Public Appearance of Antarctic***

Antarctic was publicly showcased for the first time on July 31, 2026, during an episode of Off By One Security.

Having previously joined the podcast to discuss our Windows bootkit and rootkit research, it was a great opportunity to return and share what we had been working on in the Linux ecosystem.

During this episode, we introduced Antarctic, discussed some of the differences between Windows and Linux boot internals, and shared an early look at the project ahead of Black Hat Europe.

<p align="center">
	<a href="https://www.youtube.com/watch?v=0_0h74zZJ-8">
		<img src="https://img.youtube.com/vi/0_0h74zZJ-8/maxresdefault.jpg" width="100%" alt="Off By One Security episode">
	</a>
	<br>
	<em>
		<a href="https://www.youtube.com/watch?v=0_0h74zZJ-8">Watch the full Off By One Security episode on YouTube</a>
	</em>
</p>



---



### ***🐙 DEF CON 33 - Las Vegas, 2025***

***Infecting the Boot to Own the Kernel: Bootkits and Rootkits Development***

Before Antarctic, there was Abyss.

At DEF CON 33, we presented Abyss and Benthic, two projects that brought together much of our research into Windows UEFI bootkits and kernel-mode rootkits.

Although this presentation focuses on Windows rather than Linux, we have included it here because it provides some context about where Antarctic comes from and how our research has evolved since then.

If you are interested in exploring both operating systems, this is a good starting point.

<p align="center">
	<a href="https://www.youtube.com/watch?v=iS0XJVyxA3M">
		<img src="https://img.youtube.com/vi/iS0XJVyxA3M/maxresdefault.jpg" width="100%" alt="DEF CON 33 Presentation">
	</a>
	<br>
	<em>
		<a href="https://www.youtube.com/watch?v=iS0XJVyxA3M">Watch the full DEF CON 33 presentation on YouTube</a>
	</em>
</p>



---
---
---



<div id='RelatedProjects'/>

## ***🔬 Related Research Projects***

Antarctic is just one of the projects we have been working on over the past few years.

If you are interested in other areas of firmware security, bootloader internals, kernel security, or vulnerability research, you might also find some of our other projects interesting.



### ***🏴‍☠️ Bootkit & Rootkit Research***

| Project | Description |
|:---|:---|
| [**Abyss**](https://github.com/TheMalwareGuardian/Abyss) | Our Windows UEFI bootkit research project, presented at DEF CON 33 in 2025. |
| [**Benthic**](https://github.com/TheMalwareGuardian/Benthic) | Windows kernel-mode rootkit research project and the kernel-side counterpart to Abyss. |
| [**Antarctic**](https://github.com/TheMalwareGuardian/Antarctic) | Linux UEFI bootkit and boot-chain security research, featured at Black Hat Europe 2026. |
| [**Gillyweed**](https://github.com/TheMalwareGuardian/Gillyweed) | Linux kernel-mode rootkit research based on Loadable Kernel Modules (LKMs). |
| [**Liminalis**](https://github.com/TheMalwareGuardian/Liminalis) | Linux kernel security and rootkit research based on eBPF. |



### ***🦣 Firmware Vulnerability Research***

| Project | Description |
|:---|:---|
| [**Behemoth**](https://github.com/TheMalwareGuardian/Behemoth) | Our Ghidra-based UEFI vulnerability research framework, presented at hardwear.io Netherlands 2026. |
| [**UEFI Vulnerability Research and Exploit Development**](https://github.com/TheMalwareGuardian/UEFI-Vulnerability-Research-and-Exploit-Development) | A collection of research and technical case studies covering publicly disclosed UEFI vulnerabilities. |
| [**Awesome Bring Your Own Vulnerable UEFI Application**](https://github.com/TheMalwareGuardian/Awesome-Bring-Your-Own-Vulnerable-UEFI-Application) | A collection of references related to vulnerable UEFI applications and firmware security research. |



---
---
---



<div id='Resources'/>

## ***📚 Awesome Resources***

When we first started researching bootkits and rootkits, one of the biggest challenges was simply figuring out where to start.

There was plenty of interesting research out there, but the information was scattered across specifications, academic papers, conference presentations, technical articles, source code, and individual research projects.

We spent a considerable amount of time putting all those pieces together.

That is one of the reasons why we decided to write our own book and create several repositories dedicated to collecting and organizing resources about bootkits, rootkits, firmware security, and operating system internals.

If you are interested in getting started with this kind of research, or simply want to learn more about the topics covered by Antarctic, these are some of the resources we would recommend.



### ***📖 Our Book***

- [***UEFI Bootkit Development - Windows & Linux***](https://github.com/TheMalwareGuardian/Paper-UEFI-Bootkit-Development-Windows-Linux)

	When we started researching bootkits, we wished there had been a resource that brought together the fundamentals of UEFI, operating system boot internals, and the technical concepts behind bootkit research.

	So we decided to write the resource that we would have liked to have when we started.

	The book brings together much of what we have learned throughout our research into Windows and Linux bootkits, combining theoretical foundations with technical explanations of firmware, bootloaders, and operating system internals.

	Our goal was to make these topics more approachable for researchers who are interested in low-level security but do not necessarily know where to begin.



### ***📚 Technical Resources***

- [***Awesome Bootkits & Rootkits Development***](https://github.com/TheMalwareGuardian/Awesome-Bootkits-Rootkits-Development)

	A collection of technical articles, academic papers, conference presentations, research projects, and documentation covering bootkits, rootkits, firmware security, kernel internals, reverse engineering, and malware analysis.

	We have been collecting these resources throughout our own research and continue to update the repository as we discover new material.



### ***🕰️ Historical Research***

- [***Bootkits & Rootkits Timeline***](https://github.com/TheMalwareGuardian/Bootkits-Rootkits-Timeline)

	A historical overview of bootkits and rootkits, bringing together references to publicly available research and documenting how these techniques have evolved over the years.



### ***🚀 Getting Started***

- ***[Bootkits Development Starter Pack](https://github.com/TheMalwareGuardian/Bootkits-Development-Starter-Pack)***

	A collection of introductory resources for anyone interested in learning about UEFI, boot internals, and bootkit research.



### ***🔗 Additional Resources***

- [UEFI Forum - Specifications](https://uefi.org/specifications)
- [TianoCore EDK II](https://github.com/tianocore/edk2)
- [GNU GRUB](https://www.gnu.org/software/grub/)
- [Shim](https://github.com/rhboot/shim)
- [Linux Kernel Source Code](https://github.com/torvalds/linux)
- [Linux Kernel Documentation](https://docs.kernel.org/)
- [Zstandard](https://github.com/meta/zstd)

There is always something new to learn in this field, and we hope that these resources help others find their own way into low-level security research.



---
---
---



<div id='Contact'/>

## ***📨 Contact***

Antarctic is the result of many hours spent reading source code, reverse engineering binaries, debugging boot components, experimenting with different ideas, and trying to understand why things work the way they do.

And, as with most research projects, plenty of things did not work the first time.

One of the reasons we make our projects public is that we genuinely enjoy sharing what we learn along the way.

Much of what we know today comes from the work that other researchers decided to share with the community, and we would like our projects to contribute to that same exchange of knowledge.

We're **[Alejandro](https://www.linkedin.com/in/vazquez-vazquez-alejandro)** and **[María](https://www.linkedin.com/in/mariasanjose)**, the researchers behind Antarctic, Abyss, and several other projects related to firmware and kernel security.

If you are working on something similar, have any questions about our research, are interested in collaborating, or simply want to talk about firmware, bootkits, rootkits, or low-level security, feel free to reach out.

We are always happy to meet people who share the same interests.



<table align="center" cellspacing="0" cellpadding="0">
<tr>
	<td align="center" width="340px" style="padding: 10px; vertical-align: top;">
	<img src="Images/Logos/Whoami_Alex.png" width="150px" />
	<br/>
	<a href="https://github.com/TheMalwareGuardian">
		<b>Alejandro Vázquez</b>
	</a>
	<br/>
	Security Researcher & Reverse Engineer
	</td>
	<td align="center" width="340px" style="padding: 10px; vertical-align: top;">
	<img src="Images/Logos/Whoami_Maria.png" width="138px" />
	<br/>
	<a href="https://github.com/drkrysSrng">
		<b>María San José</b>
	</a>
	<br/>
	Malware & Forensics Analyst
	</td>
</tr>
</table>
