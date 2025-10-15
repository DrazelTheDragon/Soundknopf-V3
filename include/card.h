#pragma once

#include "FS.h"
#include "SD.h"

void card_setup();
//void countItemsInDir(const char* directory, uint32_t &FolderCount, uint32_t &FileCount);
//void countAllItemsInDir(const char* directory, uint32_t &FolderCount, uint32_t &FileCount);

void card_setPlaybackDir(const char* playbackDirectory);
void card_enumeratePlaybackDirectory();
void card_enumerateDriectory();
char *card_getFilePathFromIndex(int i);
char *card_getRandomFilePath();
char *card_getPlaybackDirectory();
uint32_t card_getMaxAudioFiles();
uint32_t card_getMaxItemCountInFolder();
uint32_t card_getfolderCount();
uint32_t card_getPlayableFileCount();

uint32_t audio_getTimePlayed();
uint32_t audio_getTotalFileTIme();