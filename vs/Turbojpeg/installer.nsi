!include x64.nsh
Name "libjpeg-turbo SDK for Visual C++ 64-bit"
OutFile "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}libjpeg-turbo-1.5.91-vc64.exe"
InstallDir "c:\libjpeg-turbo64"

SetCompressor bzip2

Page directory
Page instfiles

UninstPage uninstConfirm
UninstPage instfiles

Section "libjpeg-turbo SDK for Visual C++ 64-bit (required)"
!ifdef WIN64
	${If} ${RunningX64}
	${DisableX64FSRedirection}
	${Endif}
!endif
	SectionIn RO
!ifdef GCC
	IfFileExists $SYSDIR/libturbojpeg.dll exists 0
!else
	IfFileExists $SYSDIR/turbojpeg.dll exists 0
!endif
	goto notexists
	exists:
!ifdef GCC
	MessageBox MB_OK "An existing version of the libjpeg-turbo SDK for Visual C++ 64-bit is already installed.  Please uninstall it first."
!else
	MessageBox MB_OK "An existing version of the libjpeg-turbo SDK for Visual C++ 64-bit or the TurboJPEG SDK is already installed.  Please uninstall it first."
!endif
	quit

	notexists:
	SetOutPath $SYSDIR
!ifdef GCC
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\libturbojpeg.dll"
!else
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}turbojpeg.dll"
!endif
	SetOutPath $INSTDIR\bin
!ifdef GCC
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\libturbojpeg.dll"
!else
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}turbojpeg.dll"
!endif
!ifdef GCC
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\libjpeg-62.dll"
!else
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}jpeg62.dll"
!endif
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}cjpeg.exe"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}djpeg.exe"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}jpegtran.exe"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}tjbench.exe"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}rdjpgcom.exe"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}wrjpgcom.exe"
	SetOutPath $INSTDIR\lib
!ifdef GCC
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\libturbojpeg.dll.a"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\libturbojpeg.a"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\libjpeg.dll.a"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\libjpeg.a"
	SetOutPath $INSTDIR\lib\pkgconfig
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\pkgscripts\libjpeg.pc"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\pkgscripts\libturbojpeg.pc"
!else
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}turbojpeg.lib"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}turbojpeg-static.lib"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}jpeg.lib"
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\${BUILDDIR}jpeg-static.lib"
!endif
!ifdef JAVA
	SetOutPath $INSTDIR\classes
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\java\turbojpeg.jar"
!endif
	SetOutPath $INSTDIR\include
	File "D:/Drakoulis/Local/Git/Transcoder/vs/Turbojpeg\jconfig.h"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\jerror.h"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\jmorecfg.h"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\jpeglib.h"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\turbojpeg.h"
	SetOutPath $INSTDIR\doc
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\README.ijg"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\README.md"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\LICENSE.md"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\example.txt"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\libjpeg.txt"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\structure.txt"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\usage.txt"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\wizard.txt"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\tjexample.c"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\java\TJExample.java"
!ifdef GCC
	SetOutPath $INSTDIR\man\man1
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\cjpeg.1"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\djpeg.1"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\jpegtran.1"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\rdjpgcom.1"
	File "D:/Drakoulis/Local/Git/Transcoder/deps/libjpeg-turbo-master\wrjpgcom.1"
!endif

	WriteRegStr HKLM "SOFTWARE\64 1.5.91" "Install_Dir" "$INSTDIR"

	WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\64 1.5.91" "DisplayName" "libjpeg-turbo SDK v1.5.91 for Visual C++ 64-bit"
	WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\64 1.5.91" "UninstallString" '"$INSTDIR\uninstall_1.5.91.exe"'
	WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\64 1.5.91" "NoModify" 1
	WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\64 1.5.91" "NoRepair" 1
	WriteUninstaller "uninstall_1.5.91.exe"
SectionEnd

Section "Uninstall"
!ifdef WIN64
	${If} ${RunningX64}
	${DisableX64FSRedirection}
	${Endif}
!endif

	SetShellVarContext all

	DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\64 1.5.91"
	DeleteRegKey HKLM "SOFTWARE\64 1.5.91"

!ifdef GCC
	Delete $INSTDIR\bin\libjpeg-62.dll
	Delete $INSTDIR\bin\libturbojpeg.dll
	Delete $SYSDIR\libturbojpeg.dll
	Delete $INSTDIR\lib\libturbojpeg.dll.a
	Delete $INSTDIR\lib\libturbojpeg.a
	Delete $INSTDIR\lib\libjpeg.dll.a
	Delete $INSTDIR\lib\libjpeg.a
	Delete $INSTDIR\lib\pkgconfig\libjpeg.pc
	Delete $INSTDIR\lib\pkgconfig\libturbojpeg.pc
!else
	Delete $INSTDIR\bin\jpeg62.dll
	Delete $INSTDIR\bin\turbojpeg.dll
	Delete $SYSDIR\turbojpeg.dll
	Delete $INSTDIR\lib\jpeg.lib
	Delete $INSTDIR\lib\jpeg-static.lib
	Delete $INSTDIR\lib\turbojpeg.lib
	Delete $INSTDIR\lib\turbojpeg-static.lib
!endif
!ifdef JAVA
	Delete $INSTDIR\classes\turbojpeg.jar
!endif
	Delete $INSTDIR\bin\cjpeg.exe
	Delete $INSTDIR\bin\djpeg.exe
	Delete $INSTDIR\bin\jpegtran.exe
	Delete $INSTDIR\bin\tjbench.exe
	Delete $INSTDIR\bin\rdjpgcom.exe
	Delete $INSTDIR\bin\wrjpgcom.exe
	Delete $INSTDIR\include\jconfig.h
	Delete $INSTDIR\include\jerror.h
	Delete $INSTDIR\include\jmorecfg.h
	Delete $INSTDIR\include\jpeglib.h
	Delete $INSTDIR\include\turbojpeg.h
	Delete $INSTDIR\uninstall_1.5.91.exe
	Delete $INSTDIR\doc\README.ijg
	Delete $INSTDIR\doc\README.md
	Delete $INSTDIR\doc\LICENSE.md
	Delete $INSTDIR\doc\example.txt
	Delete $INSTDIR\doc\libjpeg.txt
	Delete $INSTDIR\doc\structure.txt
	Delete $INSTDIR\doc\usage.txt
	Delete $INSTDIR\doc\wizard.txt
	Delete $INSTDIR\doc\tjexample.c
	Delete $INSTDIR\doc\TJExample.java
!ifdef GCC
	Delete $INSTDIR\man\man1\cjpeg.1
	Delete $INSTDIR\man\man1\djpeg.1
	Delete $INSTDIR\man\man1\jpegtran.1
	Delete $INSTDIR\man\man1\rdjpgcom.1
	Delete $INSTDIR\man\man1\wrjpgcom.1
!endif

	RMDir "$INSTDIR\include"
!ifdef GCC
	RMDir "$INSTDIR\lib\pkgconfig"
!endif
	RMDir "$INSTDIR\lib"
	RMDir "$INSTDIR\doc"
!ifdef GCC
	RMDir "$INSTDIR\man\man1"
	RMDir "$INSTDIR\man"
!endif
!ifdef JAVA
	RMDir "$INSTDIR\classes"
!endif
	RMDir "$INSTDIR\bin"
	RMDir "$INSTDIR"

SectionEnd
