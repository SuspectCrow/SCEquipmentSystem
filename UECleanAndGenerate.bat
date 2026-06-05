@echo off
echo - The Unreal Engine cleanup process has been started.

if exist Binaries (
    rmdir /s /q Binaries
    echo - "Binaries" folder deleted.
)

if exist Intermediate (
    rmdir /s /q Intermediate
    echo - "Intermediate" folder deleted.
)

if exist Saved (
    rmdir /s /q Saved
    echo - "Saved" folder deleted.
)

if exist DerivedDataCache (
    rmdir /s /q DerivedDataCache
    echo - "DerivedDataCache" folder deleted.
)

if not exist Plugins (
    echo - "Plugins" directory not found. Skipping plugin cleanup.
    goto Regenerate
)

echo - Waiting for plugin selection from the popup window...

for /f "delims=" %%I in ('powershell -NoProfile -Command "if (Test-Path 'Plugins') { (Get-ChildItem -Path 'Plugins' -Directory).Name | Out-GridView -Title 'Temizlenecek Eklentileri Secin (CTRL ile coklu secim)' -PassThru }"') do (
    echo - Selected plugin: "%%I"
    
    if exist "Plugins\%%I\Binaries" (
        rmdir /s /q "Plugins\%%I\Binaries"
        echo - "Plugins\%%I\Binaries" folder deleted.
    ) else (
        echo - "Plugins\%%I\Binaries" not found.
    )
    
    if exist "Plugins\%%I\Intermediate" (
        rmdir /s /q "Plugins\%%I\Intermediate"
        echo - "Plugins\%%I\Intermediate" folder deleted.
    ) else (
        echo - "Plugins\%%I\Intermediate" not found.
    )

    if exist "Plugins\%%I\Saved" (
        rmdir /s /q "Plugins\%%I\Saved"
        echo - "Plugins\%%I\Saved" folder deleted.
    ) else (
        echo - "Plugins\%%I\Saved" not found.
    )
)

:Regenerate
echo - Regenerating Unreal Engine files...

for %%f in (*.uproject) do (
    "C:\Program Files\Epic Games\Launcher\Engine\Binaries\Win64\UnrealVersionSelector.exe" /projectfiles "%%~DPFf"
)

echo - Completed