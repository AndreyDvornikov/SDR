<p align="center">
  <img src="assets/plutosdr-banner.svg" alt="PlutoSDR - лабораторный проект по SDR" width="100%" />
</p>

<p align="center">
  <a href="#быстрый-старт"><img src="https://img.shields.io/badge/build-CMake-064F8C?logo=cmake&logoColor=white" alt="CMake" /></a>
  <a href="#что-используется"><img src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white" alt="C++" /></a>
  <a href="#что-используется"><img src="https://img.shields.io/badge/SDR-ADALM--PLUTO-7B3FE4" alt="ADALM-PLUTO" /></a>
  <img src="https://img.shields.io/badge/status-lab%20work-success" alt="Статус: лабораторная работа" />
</p>

> Учебный проект по программно-определяемому радио: от первых приёмников в **GNU Radio** до управления ADALM-PLUTO через **SoapySDR**, передачи IQ-отсчётов и сохранения принятого сигнала.

## Что умеет проект

| Часть | Что делает |
|:---|:---|
| [`sdr_gui`](dev/src/main.cpp) | Интерактивный дашборд (ImGui + ImPlot): радар созвездия, осциллограф / глазковая диаграмма, БПФ-спектр и 2D-водопад, символьная синхронизация (Гарднер) и частотная синхронизация (CFO). |
| [`dev/src/dsp/`](dev/src/dsp/) | Модуляция (QPSK / BPSK), согласованная фильтрация, БПФ, детектор Гарднера ([`sync.cpp`](dev/src/dsp/sync.cpp)) и оценка CFO по двойной преамбуле ([`freq_sync.cpp`](dev/src/dsp/freq_sync.cpp)). |
| [`dev/src/sdr/`](dev/src/sdr/) | Контроллер тракта (`FullDuplex / TX / RX / Off`, Loopback), драйвер SoapySDR для Pluto и офлайн-плеер/рекордер `.pcm` файлов. |
| [`cli_main.cpp`](dev/src/cli_main.cpp) | Консольная утилита для приёма и передачи I/Q-потока в `rxdata.pcm` / `txdata.pcm`. |
| [`plot_pcm.py`](tools/plot_pcm.py) | Строит графики I и Q из записанных PCM-файлов. |
| [`GNURadio/`](GNURadio/) | Flowgraph-файлы ранних заданий: FM-приём и визуализация сигнала с ADALM-PLUTO. |
| [`DevLog.md`](DevLog.md) | Отчёты по лабораторным: схемы, ход работы, графики и материалы. |

Параметры эксперимента: пресеты **800 и 850 МГц**, **1 MSPS**, `SPS = 10`, формат `CS16` (`I, Q, I, Q, ...`).

## Быстрый старт

### Что нужно установить

- CMake 3.16+ и компилятор с поддержкой C++;
- [SoapySDR](https://github.com/pothosware/SoapySDR);
- драйвер SoapySDR для PlutoSDR / libiio;
- ADALM-PLUTO, подключённый по USB;
- для графиков: Python 3, `numpy` и `matplotlib`.

Проверить, что устройство видно через SoapySDR, можно так:

```bash
SoapySDRUtil --find
```

В выводе ожидается устройство с драйвером `plutosdr`.

### Сборка

```bash
cmake -S dev -B dev/build
cmake --build dev/build -j$(nproc)
```

После сборки в `dev/build/` появятся цели `sdr_gui`, `cli_main` и `cli_tr`.

### Запуск

```bash
# Графический дашборд (ADALM-Pluto или офлайн .pcm)
./dev/build/sdr_gui

# Или консольный приём/передача:
./dev/build/cli_main Rx --freq 1
./dev/build/cli_main Tx --freq 1
```

`--freq 1` выбирает 800 МГц, `--freq 2` - 850 МГц. В CLI-режиме создаются IQ-дампы `rxdata.pcm` и `txdata.pcm`. Посмотреть графики из Python можно так:

```bash
python3 tools/plot_pcm.py
```

> [!WARNING]
> Передача в радиоэфир регулируется законодательством. Для первых опытов лучше использовать эквивалент нагрузки, экранированное соединение или разрешённый диапазон. Частоту, мощность и усиление обязательно проверяйте перед запуском.

## Как устроен эксперимент

```mermaid
flowchart LR
    A[main.cpp: Tx\nтестовый IQ-буфер] --> B[SoapySDR]
    B --> C[ADALM-PLUTO\nTX · 800 MHz]
    C -. радиоэфир / кабель .-> D[ADALM-PLUTO\nRX · 800 MHz]
    D --> E[SoapySDR]
    E --> F[main.cpp: Rx\nrxdata.pcm]
    F --> G[plot_pcm.py\nграфики I/Q]
```

В передатчике создаётся треугольный тестовый сигнал, где I и Q имеют одинаковое значение. Для записи на передачу используются метки времени: пакет планируется немного "вперёд" относительно аппаратного времени SDR. Это помогает не отправить его слишком поздно.

## Результаты

### Графический интерфейс (`sdr_gui`)

Вкладка **"Радиоканал"** - радар I/Q созвездия, осциллограф / глазковая диаграмма и оперативное управление трактом:

<p align="center">
  <img src="images/Figure_gui_channel.png" alt="Вкладка Радиоканал: созвездие и осциллограф I/Q" width="900" />
</p>

Вкладка **"Сравнение TX / RX"** - эталонные символы и сигнал передатчика против принятого потока:

<p align="center">
  <img src="images/Figure_gui_compare.png" alt="Вкладка Сравнение TX и RX" width="900" />
</p>

Вкладка **"Спектр & Водопад"** - БПФ-спектр на 1024 точки и 2D-спектрограмма:

<p align="center">
  <img src="images/Figure_gui_waterfall.png" alt="Вкладка Спектр и Водопад" width="900" />
</p>

Вкладка **"Настройки SDR"** - параметры радиоканала, модуляция и диспетчер PCM-файлов:

<p align="center">
  <img src="images/Figure_gui_settings.png" alt="Вкладка Настройки SDR и файлы" width="900" />
</p>

### Ранние графики (CLI / Python)

На графике ниже сверху показан подготовленный TX-буфер, снизу - сигнал, записанный на приёме. В видимом участке RX заметен приход тестового сигнала.

<p align="center">
  <img src="images/Figure_1.png" alt="Сравнение переданного и принятого I/Q-сигнала" width="900" />
</p>

На втором графике показан увеличенный участок принятого I/Q-сигнала.

<p align="center">
  <img src="images/Figure_2.png" alt="Увеличенный участок принятого I/Q-сигнала" width="900" />
</p>

## Лабораторные работы

Курс начинается с радиоприёмника в GNU Radio, затем переходит к управлению
PlutoSDR из кода, обработке буферов I/Q и передаче между двумя SDR. Отчёт по
каждому занятию, схемы обработки и доступные графики находятся в
[`DevLog.md`](DevLog.md).

| Занятие | Практическая работа |
| :-- | :-- |
| 1 · 8 сентября | Архитектура ADALM-PLUTO; GNU Radio; построение FM-приёмника. |
| 2 · 15 сентября | Приёмник и передатчик в GNU Radio. |
| 3 · 22 сентября | SoapySDR/libiio; инициализация устройства и получение I/Q-отсчётов. |
| 4 · 29 сентября | Продолжение работы с устройством и буферами I/Q. |
| 5 · 6 октября | Буферы и передача сэмплов между двумя SDR. |
| 6 · 13 октября | Приём-передача сэмплов; свёртка. |
| 7 · 20 октября | Продолжение обмена сэмплами между двумя SDR. |
| 8 · 27 октября | Передатчик: модуляция QPSK, апсемплинг, свёртка; сквозной тракт и согласованная фильтрация. |

В каталоге [`GNURadio/`](GNURadio/) сохранены flowgraph-файлы GNU Radio
Companion и Python-граф, который Companion сгенерировал из одного из них.
Flowgraph приёмника включает настройку частоты PlutoSDR, FIR-фильтр,
демодулятор WFM и отображение сигнала; отдельный TX-flowgraph среди
сохранённых файлов отсутствует.

<p align="center">
  <img src="images/GnuRadio1.jpg" alt="GNU Radio: waterfall и спектр принятого сигнала" width="900" />
</p>

<p align="center">
  <img src="images/GnuRadio2.jpg" alt="GNU Radio: временная и частотная области принятого сигнала" width="900" />
</p>

## Структура

```text
.
├── assets/             # SVG для оформления репозитория
├── GNURadio/           # flowgraph-файлы и Python-граф GNU Radio
├── dev/
│   ├── CMakeLists.txt  # сборка sdr_gui, cli_main, cli_tr
│   ├── hdr/            # заголовочные файлы (dsp/, sdr/, ui/)
│   └── src/
│       ├── dsp/        # modulation, filters, fft, sync (Гарднер), freq_sync (CFO)
│       ├── sdr/        # sdr_controller, sdr_soapy, pcm_player
│       ├── ui/         # dashboard, widgets, theme
│       └── main.cpp    # точка входа sdr_gui
├── DevLog.md           # журнал занятий
└── tools/
    └── plot_pcm.py     # визуализация IQ-дампов
```
---

<p align="center">
  Сделано в учебных целях · <a href="https://github.com/pothosware/SoapySDR">SoapySDR</a> · ADALM-PLUTO
</p>
