#include <Arduino.h>
#include <vector>

#include "FS.h"
#include "SD.h"
#include <SPI.h>

#include "defines.h"
#include "display.h"
#include "card.h"


std::vector<String> fileList;
std::vector<String> itemsInFolder;

char randomFilePathChar[256];
char fileFromIndexChar[256];
char playbackDirectoryChar[256];
String playbackDirectory_;

uint32_t max_Audiofilles = 0;
uint32_t maxItemCountInFolder = 0;
uint32_t max_folderCount = 0;



//returns the total audio files on the sd card
uint32_t card_getMaxAudioFiles(){
  return max_Audiofilles;
}

//retruns the maximum amount of item in a single folder (Used for verktor init)
uint32_t card_getMaxItemCountInFolder(){
  return maxItemCountInFolder;
}

//returns the total folder count on the sd card
uint32_t card_getfolderCount(){
  return maxItemCountInFolder;
}

//Set the directory from wich a random mp3 will be selected
void card_setPlaybackDir(const char* playbackDirectory){
  playbackDirectory_ = playbackDirectory;
}

//Scan the plackback directory and put the full filename in the apropriate vektor fileList
void card_enumeratePlaybackDirectory(){
  std::vector<String> dirStack; // Stack to hold directories to process
  dirStack.push_back(playbackDirectory_);
  fileList.clear();

  while (!dirStack.empty()) {
    String currentDir = dirStack.back(); // Get the last directory
    dirStack.pop_back(); // Remove it from the stack

    // Open the current directory
    File root = SD.open(currentDir.c_str());
    if (!root) {
      Serial.printf("[%lum] Failed to open directory: %s\n", millis(), currentDir.c_str());
      continue;
    }

    // Iterate through the contents of the directory
    while (true) {
      File entry = root.openNextFile();
      if (!entry) {
        break; // No more files
      }

      const char* entryName = entry.name();

      if (entry.isDirectory()) {
        // Skip hidden/system folders
        if (strcmp(entryName, "System Volume Information") == 0 ||
            strcmp(entryName, "FOUND.000") == 0 || 
            entryName[0] == '.') {
          entry.close();
          continue;
        }

        #ifdef debug_Card
          Serial.printf("[%lum] Folder: %s/%s\n", millis(), currentDir.c_str(), entryName);
        #endif

        // Add subdirectory to stack
        dirStack.push_back(currentDir + "/" + entryName);
      }else {
        // Check if the file is an MP3
        size_t nameLen = strlen(entryName);
        if (entryName[0] == '.' ||
            nameLen > 4 &&
            entryName[nameLen - 4] == '.' &&
            tolower(entryName[nameLen - 3]) == 'm' &&
            tolower(entryName[nameLen - 2]) == 'p' &&
            tolower(entryName[nameLen - 1]) == '3') {
          
          //add the mp3 file to the end of the vector
          fileList.push_back(currentDir + "/" + entryName);
          #ifdef debug_Card
            Serial.printf("[%lum] File: %s/%s\n", millis(), currentDir.c_str(), entryName);
            } else {
              Serial.printf("[%lum] Skipped file: %s/%s\n", millis(), currentDir.c_str(), entryName);
          #endif
        }  
      }
      entry.close();
    }
    root.close();
  }
  #ifdef debug_Card
    for (size_t i = 0; i < fileList.size(); ++i) {
      Serial.printf("Index %lu: %s\n", i, fileList[i].c_str());
    }
  #endif
}

//Scan the playback directory and put the filname in the vector itemsInFolder
void card_enumerateDriectory(){
  itemsInFolder.clear();
  // Open the current directory
  File root = SD.open(playbackDirectory_);
  if (!root) {
    Serial.printf("[%lum] Failed to open directory: %s\n", millis(), playbackDirectory_);
    return;
  }

  // Iterate through the contents of the directory
  while (true) {
    File entry = root.openNextFile();
      if (!entry) {
        break; // No more files
      }

      const char* entryName = entry.name();

      if (entry.isDirectory()) {
        // Skip hidden/system folders
        if (strcmp(entryName, "System Volume Information") == 0 ||
            strcmp(entryName, "FOUND.000") == 0 || 
            entryName[0] == '.') {
          entry.close();
          continue;
        }

        #ifdef debug_Card
          Serial.printf("[%lum] Folder: %s/%s\n", millis(), playbackDirectory_, entryName);
        #endif

        // Add subdirectory to stack
        itemsInFolder.push_back(entryName);
      }else {
        // Check if the file is an MP3
        size_t nameLen = strlen(entryName);
        if (entryName[0] == '.' ||
            nameLen > 4 &&
            entryName[nameLen - 4] == '.' &&
            tolower(entryName[nameLen - 3]) == 'm' &&
            tolower(entryName[nameLen - 2]) == 'p' &&
            tolower(entryName[nameLen - 1]) == '3') {
          
        //add the mp3 file to the end of the vector
        itemsInFolder.push_back(entryName);
        #ifdef debug_Card
          Serial.printf("[%lum] File: %s/%s\n", millis(), playbackDirectory_, entryName);
          } else {
            Serial.printf("[%lum] Skipped file: %s/%s\n", millis(), playbackDirectory_, entryName);
        #endif
      }  
    }
    entry.close();
  }
  root.close();
  #ifdef debug_Card
    for (size_t i = 0; i < itemsInFolder.size(); ++i) {
      Serial.printf("Index %lu: %s\n", i, itemsInFolder[i].c_str());
    }
  #endif
}


//Unused?
void countAllItemsInDir(const char* startDir, uint32_t &FolderCount, uint32_t &FileCount) {
  std::vector<String> dirStack; // Stack to hold directories to process
  dirStack.push_back(String(startDir));

  while (!dirStack.empty()) {
    String currentDir = dirStack.back(); // Get the last directory
    dirStack.pop_back(); // Remove it from the stack

    // Open the current directory
    File root = SD.open(currentDir.c_str());
    if (!root) {
      Serial.printf("[%lum] Failed to open directory: %s\n", millis(), currentDir.c_str());
      continue;
    }

    // Iterate through the contents of the directory
    while (true) {
      File entry = root.openNextFile();

      if (!entry) {
        break; // No more files
      }

      const char* entryName = entry.name();

      if (entry.isDirectory()) {
        // Skip hidden/system folders
        if( strcmp(entryName, "System Volume Information") == 0 ||
            strcmp(entryName, "FOUND.000") == 0 || 
            entryName[0] == '.') {
          entry.close();
          continue;
        }

        FolderCount++;

        #ifdef debug_Card
          Serial.printf("[%lum] Folder %lu: %s/%s\n", millis(), FolderCount, currentDir.c_str(), entryName);
        #endif

        // Add subdirectory to stack
        dirStack.push_back(currentDir + "/" + entryName);
      } else {
        // Check if the file is an MP3
        size_t nameLen = strlen(entryName);
        if (entryName[0] == '.' &&
            nameLen > 4 &&
            entryName[nameLen - 4] == '.' &&
            tolower(entryName[nameLen - 3]) == 'm' &&
            tolower(entryName[nameLen - 2]) == 'p' &&
            tolower(entryName[nameLen - 1]) == '3') {

          FileCount++;

          #ifdef debug_Card
            Serial.printf("[%lum] File %lu: %s/%s\n", millis(), FileCount, currentDir.c_str(), entryName);
          #endif
        } else {
          #ifdef debug_Card
            Serial.printf("[%lum] Skipped file: %s/%s\n", millis(), currentDir.c_str(), entryName);
          #endif
        }
      }
    entry.close();
    }
  root.close();
  }
}

//Initial Scan of the sc card. Used to reserve memory for the vectors
void SdCardScanInit(const char* startDir, uint32_t &FolderCount, uint32_t &FileCount){
  uint32_t Itenms_In_dir = 0; //Varaiable the keep track of the itmescount in dir
  std::vector<String> dirStack; // Stack to hold directories to process
  dirStack.push_back(String(startDir)); //Move the start directory into the stack

  while (!dirStack.empty()) {
    String currentDir = dirStack.back(); // Get the last directory
    dirStack.pop_back(); // Remove it from the stack
    Itenms_In_dir = 0; 

    // Open the current directory
    File root = SD.open(currentDir.c_str());
    if (!root) { //Continue to the next directory if the current one fails to open
      Serial.printf("[%lum] Failed to open directory: %s\n", millis(), currentDir.c_str());
      continue;
    }

    // Iterate through the contents of the directory
    while (true) {
      File entry = root.openNextFile();
      if (!entry) {
        break; // No more files
      }
      const char* entryName = entry.name();
      if (entry.isDirectory()) {
        // Skip hidden/system folders
        if (strcmp(entryName, "System Volume Information") == 0 ||
            strcmp(entryName, "FOUND.000") == 0 || 
            entryName[0] == '.') {
          entry.close();
          continue;
        }

        FolderCount++;
        Itenms_In_dir++;
        #ifdef debug_Card
          Serial.printf("[%lum] Folder %lu: %s/%s has been added to the stack\n", millis(), FolderCount, currentDir.c_str(), entryName);
        #endif

        // Add subdirectory to stack
        dirStack.push_back(currentDir + "/" + entryName);
      } else {
        // Check if the file is an MP3 and not a fidden file
        size_t nameLen = strlen(entryName);
        if (entryName[0] == '.' ||
            nameLen > 4 &&
            entryName[nameLen - 4] == '.' &&
            tolower(entryName[nameLen - 3]) == 'm' &&
            tolower(entryName[nameLen - 2]) == 'p' &&
            tolower(entryName[nameLen - 1]) == '3') {

          FileCount++;
          Itenms_In_dir++;
          #ifdef debug_Card
            Serial.printf("[%lum] File %lu: %s/%s\n", millis(), FileCount, currentDir.c_str(), entryName);
          #endif
        } 
        #ifdef debug_Card 
          else {
            Serial.printf("[%lum] Skipped file: %s/%s\n", millis(), currentDir.c_str(), entryName);
          }
        #endif
      }
      entry.close();
    }
    root.close();
    if (Itenms_In_dir > maxItemCountInFolder){
      maxItemCountInFolder = Itenms_In_dir;
      #ifdef debug_Card
        Serial.printf("[%lum] %lu items in %s. maxItemCountInFolder is %lu\n", millis(), Itenms_In_dir, currentDir.c_str(), maxItemCountInFolder);
      #endif
    }
    #ifdef debug_Card
      else{
        Serial.printf("[%lum] %lu items in %s.  maxItemCountInFolder did not increase\n", millis(), Itenms_In_dir, currentDir.c_str());
      }
    #endif
  }
}

//Returns a file from Index
char *card_getFilePathFromIndex(int i){
  String fileFromIndex = fileList.at(i);
  memcpy(fileFromIndexChar,fileFromIndex.c_str(),255);
  return (fileFromIndexChar);
}

//returns a random path to a mp3 file
char *card_getRandomFilePath(){
  String randomfile = fileList.at(random(fileList.size()));
  memcpy(randomFilePathChar,randomfile.c_str(),255);

  return randomFilePathChar;
}

//returns the playbackdirecktory
char *card_getPlaybackDirectory(){
  memcpy(playbackDirectoryChar, playbackDirectory_.c_str(),255);
  return playbackDirectoryChar;
}

//returns the count of entryis in the FileList vector
uint32_t card_getPlayableFileCount(){
  return fileList.size();
}

//SD card setup
void card_setup(){
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);
  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);
  SD.begin(SD_CS);
  delay(10);
  while(!SD.begin(SD_CS)){
    Serial.println("Error talking to SD card!");
    display_setMode(dismode_SdCardError);
  }
  display_setMode(dismode_SdCardScan);
  SdCardScanInit("/", max_folderCount, max_Audiofilles);
  fileList.reserve(max_Audiofilles);
  itemsInFolder.reserve(maxItemCountInFolder);
  display_setMode(dismode_SdCardInfo);
  display_setModeInNCycles(dismode_playing, 60);
}