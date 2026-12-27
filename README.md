# Unreal Speccy

**EN** | [RU](#ru)

Unreal Speccy emulator (TS-Labs version) with fixes for ZX Evolution TS-Conf and the ZX Trinity sound card.

Base: [tslabs/zx-evo](https://github.com/tslabs/zx-evo) `pentevo/unreal`, commit `02d4daf` (2024-07-08). The first
commit of this repository is that code unchanged, so `git diff` against it shows exactly what was changed here.

## [Download the latest release](https://github.com/Zeizwell/unreal/releases/latest)

**[Windows x64](https://github.com/Zeizwell/unreal/releases/latest/download/Unreal-x64.zip)** · [Windows 32-bit](https://github.com/Zeizwell/unreal/releases/latest/download/Unreal-Win32.zip)

Extract the entire ZIP to a writable folder and run `Unreal.exe`. Keep the EXE and DLLs from the same package together. The included `wc.img` boots Wild Commander v1.11 rc6 with the Trinity SNDH player registered. Back up your own disk image before updating. The release ZIPs include both Trinity DLLs. The archives in `Unreal/bin` contain the standalone emulator with built-in AY FX.

For SNDH playback use the release ZIP with `trinity_card.dll`. To keep an existing Wild Commander image, copy [SNDH.WMF](https://github.com/Zeizwell/unreal/releases/latest/download/SNDH.WMF) into `WC` and add `SNDH.WMF` under `[PLUGINS]` in `WC/wc.ini`. Open a track up to 120 KiB. Space pauses, Left/Right seek 10 seconds, Up/Down switch subtunes and Esc stops playback.

The release uses `[AY]` settings `Chip=YM`, `Scheme=CHRV`, `AYFX=1`. The bundled Trinity DLL handles both TurboSound chips (`#FF` and `#FE`). Older single-chip DLLs still handle `#FF` only.

For GS audio keep `[SOUND] GSType=BASS`. The optional `GSType=TRIN` connects GS ports to `trinity_gs.dll` for testing. It currently produces no GS audio.

## Changes

- **SD card write** (`sdcard.cpp`): after a write the card moves on to the next state; in the original a write
  hangs (`#E1`).
- **PS/2 keyboard log** (`input.cpp`): the mouse no longer gets into the log; when the window gets focus back, keys
  that were held are released (Alt / Ctrl / Shift used to stick).
- **Mouse** (`input.cpp`): moved by the Windows cursor from the window centre (with the screen scale), for systems
  where DirectInput gives absolute positions in relative mode. `MouseDiv` in the ini.
- Fixed missing tiles at the right edge in TS-Conf text mode. Both builds include dual AY with FX API 3 on each chip.
- **X offset in text mode** (`drawers.cpp`): GXOFFS works in the TS-Conf text mode, as on the hardware.
- **AY FX** (`sndchip.cpp`, `[AY] AYFX=1`, checkbox on the AY page): ZX Trinity timer effects on the AY ports
  (SID, Sync, FM, Env FM, PWM sweep), built-in model.
- **ZX Trinity card** (`trincard.cpp`): if `trinity_card.dll` lies next to `Unreal.exe` (and `AYFX=1`), the card
  is the real one - its firmware on a hardware model: service packets, slots, Atari SNDH self-player. The emulator routes timed writes to the corresponding PSG. Card console -
  `trinity_card.log`. The DLL comes as a binary with the releases.
- **Frame log** (`savesnd.cpp`, `sound.cpp`): sound record type `.f2l` - AY registers of both chips per frame
  plus AY FX state, for comparing players.

## Build

Visual Studio 2022 Build Tools (or newer), toolset **v142**:

```
MSBuild Unreal_2017.sln -p:Configuration="Release Unreal" -p:Platform=x64
```

Post-build errors at the end (TS-Labs packaging) do not matter: `Unreal\bin\x64\Release\Unreal.exe` is built.

## License

The original repository has no license file. Parts of the code are marked "public domain" by SMT (the author of
Unreal Speccy); the YM2203 core comes from MAME (Jarek Burczynski, Tatsuyuki Satoh) under its own terms. All
rights to the original code stay with its authors; this fork only adds the changes listed above.

---

<a name="ru"></a>
# Unreal Speccy (RU)

[EN](#unreal-speccy) | **RU**

Эмулятор Unreal Speccy (версия TS-Labs) с исправлениями TS-Conf (ZX Evolution) и звуковой картой ZX Trinity.

Основа: [tslabs/zx-evo](https://github.com/tslabs/zx-evo) `pentevo/unreal`, коммит `02d4daf` (2024-07-08). Первый
коммит этого репозитория - этот код без изменений, так что `git diff` от него показывает ровно то, что изменено здесь.

## [Скачать последнюю версию](https://github.com/Zeizwell/unreal/releases/latest)

**[Windows x64](https://github.com/Zeizwell/unreal/releases/latest/download/Unreal-x64.zip)** · [Windows 32 бита](https://github.com/Zeizwell/unreal/releases/latest/download/Unreal-Win32.zip)

Распакуйте ZIP целиком в папку с правом записи и запустите `Unreal.exe`. Используйте EXE и DLL из одного комплекта. В комплект входит новый образ `wc.img` с Wild Commander v1.11 rc6 и подключённым плеером Trinity SNDH. Перед обновлением сохраните свой образ. В ZIP из релиза входят обе DLL Trinity. Архивы в `Unreal/bin` содержат автономную сборку со встроенной моделью AY FX.

Для SNDH скачайте ZIP релиза с `trinity_card.dll`. Если у вас свой образ Wild Commander, скопируйте [SNDH.WMF](https://github.com/Zeizwell/unreal/releases/latest/download/SNDH.WMF) в каталог `WC` и добавьте строку `SNDH.WMF` в секцию `[PLUGINS]` файла `WC/wc.ini`. Откройте трек до 120 КиБ. Пробел ставит на паузу, ←/→ перематывают на 10 секунд, ↑/↓ меняют мелодию, Esc останавливает плеер.

В секции `[AY]` уже выставлены `Chip=YM`, `Scheme=CHRV`, `AYFX=1`. В режиме TurboSound комплектная DLL обслуживает оба чипа (`#FF` и `#FE`). Старые одночиповые DLL по-прежнему обслуживают только `#FF`.

Для звука GS оставьте `GSType=BASS` в секции `[SOUND]`. Режим `GSType=TRIN` подключает порты GS к `trinity_gs.dll` для тестирования. Звук GS в этом режиме пока отсутствует.

## Изменения

- **Запись на SD** (`sdcard.cpp`): после записи карта переходит к следующему состоянию; в оригинале запись
  виснет (`#E1`).
- **Лог клавиатуры PS/2** (`input.cpp`): мышь больше не попадает в лог; при возврате фокуса окну отпускаются
  клавиши, которые держали (раньше залипали Alt / Ctrl / Shift).
- **Мышь** (`input.cpp`): движется по курсору Windows от центра окна (с учётом масштаба экрана) - для систем, где
  DirectInput в относительном режиме отдаёт абсолютную позицию. `MouseDiv` в ini.
- Исправлено пропадание тайлов справа в текстовом режиме TS-Conf. В обеих сборках работают два AY с FX API 3 на каждом чипе.
- **X-офсет в текстовом режиме** (`drawers.cpp`): GXOFFS работает в текстовом режиме TS-Conf, как на железе.
- **AY FX** (`sndchip.cpp`, `[AY] AYFX=1`, галочка на странице AY): таймерные эффекты ZX Trinity на портах AY
  (SID, Sync, FM, Env FM, свип PWM), встроенная модель.
- **Карта ZX Trinity** (`trincard.cpp`): если рядом с `Unreal.exe` лежит `trinity_card.dll` (и `AYFX=1`), карта
  настоящая - её прошивка на модели железа: служебные пакеты, слоты, самоплеер Atari SNDH. Эмулятор направляет записи в нужный чип с учётом времени. Консоль карты - `trinity_card.log`.
  DLL - бинарником в релизах.
- **Покадровый лог** (`savesnd.cpp`, `sound.cpp`): тип записи звука `.f2l` - регистры AY обоих чипов по
  кадрам плюс состояние AY FX, для сравнения плееров.

## Сборка

Visual Studio 2022 Build Tools (или новее), набор **v142**:

```
MSBuild Unreal_2017.sln -p:Configuration="Release Unreal" -p:Platform=x64
```

Ошибки post-build в конце (упаковка TS-Labs) не мешают: `Unreal\bin\x64\Release\Unreal.exe` уже собран.

## Лицензия

В исходном репозитории файла лицензии нет. Часть кода помечена SMT (автор Unreal Speccy) как «public domain»;
ядро YM2203 взято из MAME (Jarek Burczynski, Tatsuyuki Satoh) на его условиях. Все права на исходный код - у его
авторов; этот форк добавляет только перечисленные изменения.
