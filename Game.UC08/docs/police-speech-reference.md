# Полицейская рация Undercover: справочник для чтения

Справочник только для чтения. Он не проигрывает звук, не загружает банки и не меняет состояние игры. Он относится к `Game.UC08` и поддерживаемому `nfs.exe`; данные Most Wanted сюда не входят.

## События

[PoliceSpeechCatalog.h](../include/NFSMODSDK/Game.UC08/Audio/PoliceSpeechCatalog.h) содержит все **242 события** из таблицы дескрипторов EXE. Порядок и имена сверены также с `copspeech_ru.evt` и `copspeech_en.evt`. Ищи по точному имени: например, `CallForRB_sub` и `RBAverted` — разные события. `PoliceSpeechEvent` индексирует справочник, а не таблицу идентификаторов движка.

Событие — то, что запрашивает код. При воспроизведении движок выбирает одну или несколько аудиозаписей с учётом голоса, языка и контекста. Совпадение имени банка с именем события помогает ориентироваться, но не гарантирует, что событие использует только этот банк.

## Аудиозаписи

[police-speech-banks.tsv](police-speech-banks.tsv) перечисляет все **750 членов банка на язык** из штатных `.hdr`, `.sth` и `.dat`-архивов. В RU — 11 109 аудиозаписей, в EN — 15 677. Счётчик включает служебные звуки и фрагменты: это не число уникальных фраз.

| Колонка | Что означает |
| --- | --- |
| `locale` | `ru` или `en` |
| `bank_member` | Оригинальный путь внутри архива без расширения |
| `event_name_match` | Совпадение имени с событием: буквально или после префикса `09`. Пусто = соответствие по имени не найдено |
| `header_group_hex` | Первое 16-битное поле `.hdr` в hex; не путать с ID события или ключом из лога |
| `sample_count` | Число 12-байтовых записей `.sth`, сверено с числом в `.hdr`. Записи внутри члена идут от `0` до `sample_count - 1` |
| `dat_offset_hex`, `dat_size` | Смещение и размер всего члена в `copspeechdat_<locale>.big`, не смещение фрагмента из лога |

Например, у `CallForRB_sub` есть банки `CallForRB_sub\02` … `CallForRB_sub\05`. TSV не содержит аудио, транскрипций или таблицы фактического выбора фрагментов движком.

## Передача события в существующую рацию Police Career

Мод передаёт штатный дескриптор в уже существующий `PlayPoliceSpeech`. Пример для участка кода, где уже получены подходящие метаданные, голосовой актор и аргументы выбранного события:

```cpp
#include <NFSMODSDK/Core/GameMemory.h>
#include <NFSMODSDK/Game.UC08/Audio/PoliceSpeechCatalog.h>
#include "audio/native_police_radio.hpp"

bool QueueStockLine(NFSMODSDK::UC08::PoliceSpeechEvent event, void* metadata, void* actor,
                    const void* values, unsigned valueBytes, bool playForced)
{
    const auto* entry = NFSMODSDK::UC08::GetPoliceSpeechEvent(event);
    if (!entry)
        return false;

    const auto* descriptor = reinterpret_cast<const void*>(
        NFSMODSDK::GameMemory::Rebase(entry->descriptorVa));
    return pc::nfs::PlayPoliceSpeech({descriptor, metadata, actor, values, valueBytes}, playForced);
}
```

Вызывай из сервиса SoundAI после валидации EXE и инициализации `GameMemory`. Дескриптор статический, актор и метаданные принадлежат игре; состав аргументов зависит от события. Пустой набор аргументов не универсален. `true` от `PlayPoliceSpeech` означает принятие запроса, не начало звука. `playForced` снимает интервалы в моде, а не подменяет штатный выбор клипа. Для проверки конкретного проигрывания используй `clip=банк:смещение -> event=Имя` в `PoliceCareer.log`.

## Обновление из игры

```powershell
python Game.UC08/tools/generate_police_speech_catalog.py --game-dir "<папка игры>" --evidence "<путь к speech-events.json>"
```

Передай `--check`, чтобы проверить существующие файлы без перезаписи. Источник `speech-events.json`: `disassembly/evidence/sessions/2026-10-16/audio-events/static-03/` в репозитории Police Career. Генератор сверяет SHA-256 EXE, байты и имена дескрипторов, таблицы EVT обоих языков, состав архивов и количество записей. Справочник не выдаёт статическую проверку за игровой тест.
