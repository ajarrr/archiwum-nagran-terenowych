// Created by ajarrr on 12/20/26.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Video {
    int video_id;
    char video_title[80];
    char video_geolocation[80];
    int *video_timestamp;
    size_t timestamp_count;
}Video;
typedef struct Archive {
    Video video;
    struct Archive *next;
}Archive;

typedef enum ArchiveOptions {
    ShowArchive=1,
    ModifyArchive,
    ExportArchive,
    ImportArchive,
    ExitArchive,
} MainMenuOptions;
void showMainMenu() {
    printf("\n\nWitaj w [Archiwum nagrań terenowych]!");
    for (int i = 0; i <= ExitArchive; i++) {
        switch (i) {
            case ShowArchive:
                printf("\n%i. Wyswietl cale archiwum.",i); break;
            case ModifyArchive:
                printf("\n%i. Zmodyfikuj cale archiwum. [Dodaj/Usun/Zmien nagrania]",i); break;
            case ExportArchive:
                printf("\n%i. Zapisz cale archium. [Export]",i); break;
            case ImportArchive:
                printf("\n%i. Wczytaj cale archiwum. [Import]",i); break;
            case ExitArchive:
                printf("\n%i. Opusc archiwum. [Exit]",i); break;
            default: break;
        }
    }
    printf("\nCo dzisiaj planujesz zrobic?\nOpcja:");
}

typedef enum VideoOptions {
    VideoShow=1,
    VideoAdd,
    VideoRemove,
    VideoAddTimestamp,
    VideoModifyTitle,
    VideoModifyGeolocation,
    VideoShowFilteredByID,
    VideoShowFilteredByGeolocation,
    BackToMainMenu,
} ModifyMenuOptions;
void showModifyMenu() {
    printf("\n\nWitaj w sekcji modyfikacji [Archiwum nagrań terenowych]");
    for (int i = 0; i <= BackToMainMenu; i++) {
        switch (i) {
            case VideoShow:
                printf("\n%i. Wyswietl wybrany film z archiwum.",i); break;
            case VideoAdd:
                printf("\n%i. Dodaj nowy film do archiwum.",i); break;
            case VideoRemove:
                printf("\n%i. Usun wybrany film z archiwum.",i); break;
            case VideoAddTimestamp:
                printf("\n%i. Dodaj znaczniki czasu do wybranego filmu z archiwum.",i); break;
            case VideoModifyTitle:
                printf("\n%i. Zmien tytul z wybranego filmu z archiwum.",i); break;
            case VideoModifyGeolocation:
                printf("\n%i. Zmien lokalizacje z wybranego filmu z archiwum.",i); break;
            case VideoShowFilteredByID:
                printf("\n%i. Wyswietl wyfiltrowane filmy na podstawie wybranego ID z archiwum.",i); break;
            case VideoShowFilteredByGeolocation:
                printf("\n%i. Wyswietl wyfiltrowane filmy na podstawie wybranej lokalizacji z archiwum.",i); break;
            case BackToMainMenu:
                printf("\n%i. Powrot do glownego menu wyborow.",i); break;
            default: break;
        }
    }
    printf("\nCo dzisiaj planujesz zrobic?\nOpcja:");
}

bool videoAdd(Archive **archive, Video video);
bool videoRemove(Archive **archive, int id);

bool videoAddTimestamp(Archive *archive, int id);
bool videoModifyTitle(Archive *archive, int id);
bool videoModifyGeolocation(Archive *archive, int id);

void videoShow(const Archive *archive, int id);
void videoShowFilteredByID(const Archive *archive, int id);
void videoShowFilteredByGeolocation(
    const Archive *archive, const char *geolocation
);

void showArchive(const Archive *archive);
void modifyArchive(Archive **archive) {
    int modifyMenuOption=0;
    do {
        showModifyMenu();
        scanf("%i",&modifyMenuOption);

        switch (modifyMenuOption) {
            case VideoAdd:
                videoAdd(); break;
            case VideoRemove:
                videoRemove(); break;
            case VideoAddTimestamp:
                videoAddTimestamp(); break;
            case VideoModifyTitle:
                videoModifyTitle(); break;
            case VideoModifyGeolocation:
                videoModifyGeolocation(); break;
            case VideoShowFilteredByID:
                videoShowFilteredByID(); break;
            case VideoShowFilteredByGeolocation:
                videoShowFilteredByGeolocation(); break;
            default: break;
        }
    } while (modifyMenuOption != BackToMainMenu);
};
bool exportArchive(const Archive *archive);
bool importArchive(Archive **archive);
void freeArchive(Archive **archive);

int main() {
    int mainMenuOption=0;
    Archive *archive = NULL;

    do {
        showMainMenu();
        scanf("%i",&mainMenuOption);

        switch (mainMenuOption) {
            case ShowArchive:
                showArchive(archive); break;
            case ModifyArchive:
                modifyArchive(&archive); break;
            case ExportArchive:
                exportArchive(archive); break;
            case ImportArchive:
                importArchive(&archive); break;
            default: break;
        }
    } while(mainMenuOption != ExitArchive);

    return 0;
}