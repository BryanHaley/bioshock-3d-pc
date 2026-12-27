// The list of level files to download.

#include "bioshock.h"

DownloadManager *DownloadManager_Create(DownloadManager *downloads) {
  int file[68];
  int count;
  unsigned int i;
  int url_kind;
  App *app;

  if (downloads == NULL) {
    downloads = (DownloadManager *)operator_new(188);
    if (downloads == NULL) {
      downloads = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    downloads->methods = (int)DownloadManager_methods;
    downloads->downloader = HttpDownloader_Create(NULL);
    TextFile_Create((TextFile *)file);
    if (TextFile_OpenFromDisk((TextFile *)file, "bio3d.idx") != 0) {
      TextFile_NextLine((TextFile *)file);
      count = (int)TextFile_ReadInt((TextFile *)file);
      for (i = 0; i < (unsigned int)(count & 255); i = (i + 1) & 255) {
        TextFile_NextLine((TextFile *)file);
        *(int *)((int)downloads + i * 4 + 32) = (int)TextFile_ReadInt((TextFile *)file);
      }
    }
    TextFile_Destroy((TextFile *)file, 0);
    TextFile_Create((TextFile *)file);
    if (TextFile_OpenFromDisk((TextFile *)file, "daturl.txt") != 0) {
      url_kind = (int)TextFile_ReadInt((TextFile *)file) & 255;
      if (url_kind == 0) {
        TextFile_ReadLine((TextFile *)file, downloads->base_url, 100);
        TextFile_NextLine((TextFile *)file);
      } else if (url_kind == 1) {
        TextFile_NextLine((TextFile *)file);
        TextFile_ReadLine((TextFile *)file, downloads->base_url, 100);
      }
    } else {
      STRCPY(downloads->base_url,
             "http://gcd.igstudios.in/pub/US/downloadfile.jsp\?gname=bioshock3d&model=Motov750&cid=");
      downloads->unknown_b8 = 0;
    }
    TextFile_Destroy((TextFile *)file, 0);
    app = GetApp();
    downloads->free_space = VCALL(app->game->engine->files, FILE_GET_POSITION)(app->game->engine->files);
  }
  return downloads;
}

int DownloadManager_Cancel(DownloadManager *downloads) {
  HttpDownloader *no_downloader;

  no_downloader = NULL;
  downloads->retry_count = 0;
  Level_ChangeState(GetApp()->game->level, 29, 10);
  if (downloads->downloader != NULL) {
    HttpDownloader_Destroy(downloads->downloader, 1);
    downloads->downloader = no_downloader;
  }
  return 0;
}

int DownloadManager_CountMissingBytes(DownloadManager *downloads) {
  char file_name[20];
  char number_text[20];
  char *name_pointer;
  int name;
  int counted;
  int index;
  DownloadManager *entry;
  ResourceManager *resources;
  int is_cached;
  int name_chars;
  int size;
  int total;

  counted = 1;
  downloads->bytes_needed = 0;
  index = 1;
  do {
    SPRINTF(number_text, "%d", index);
    STRCPY(file_name, "bio");
    STRCAT(file_name, number_text);
    STRCAT(file_name, ".dat");
    entry = (DownloadManager *)((int)downloads + index);
    if (entry->file_states == 2) {
      resources = GetApp()->game->resources;
      name_pointer = file_name;
      String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
      is_cached = ResourceManager_IsArchiveOpen(resources, (BoundingBox *)&name);
      name_chars = name;
      FREE(name_chars);
      if (is_cached == 0) {
        size = *(int *)((int)downloads + index * 4 + 28);
        total = downloads->bytes_needed;
        downloads->bytes_needed = total + size;
      } else {
        entry->file_states = 1;
      }
    }
    index = (short)(index + 1);
  } while (index < 8);
  downloads->has_counted_bytes = counted;
  return downloads->bytes_needed;
}

void DownloadManager_Draw(DownloadManager *downloads) {
  char status[100];
  App *app;
  App *app2;
  int screen_width;
  int received;
  int percent;
  BrewHelpers *helpers;
  TextDrawer *text;
  char *status_text;
  App *app3;
  int now;
  int start_time;
  unsigned int timeout;
  unsigned char retry;
  BrewHelpers *helpers2;
  int y;

  app = GetApp();
  VCALL(app->game->sound, SOUND_STOP)(app->game->sound);
  app2 = GetApp();
  screen_width = VCALL(app2->game->renderer, RENDERER_GET_WIDTH)(app2->game->renderer);
  TextDrawer_DrawText(GetApp()->game->text, "Cancel", screen_width - 40, 280, 16, 0);
  if (downloads->downloader == NULL) {
    return;
  }
  switch (HttpDownloader_GetState(downloads->downloader)) {
  case 2:
    received = HttpDownloader_GetBytesReceived(downloads->downloader);
    percent = (int)((unsigned int)(100 * received) / (unsigned int)HttpDownloader_GetTotalBytes(downloads->downloader) +
                    25 * downloads->files_present * 4) /
              downloads->files_required;
    memcpy(status, empty_percent_text, 100);
    helpers = GET_HELPER();
    if (GetApp()->game->level->is_download_debug_shown != 0) {
      helpers->sprintf(status, "Downloading.. %02d", percent);
      TextDrawer_DrawText(GetApp()->game->text, status, 0, 290, 10, 1);
      text = GetApp()->game->text;
      status_text = downloads->downloader->url;
      y = 270;
    } else {
      helpers->sprintf(status, "Downloading(%02d)... ", percent);
      app3 = GetApp();
      text = app3->game->text;
      y = 100;
    draw_status:;
      status_text = status;
    }
    TextDrawer_DrawText(text, status_text, 0, y, 10, 1);
    break;
  case 1:
    now = AEE_GETUPTIMEMS();
    start_time = HttpDownloader_GetTimeout(downloads->downloader);
    timeout = HttpDownloader_GetTimeout(downloads->downloader);
    memcpy(status, empty_request_text, 100);
    retry = *(signed char *)&downloads->retry_count;
    helpers2 = GET_HELPER();
    if (GetApp()->game->level->is_download_debug_shown != 0) {
      y = 290;
      helpers2->sprintf(status, "Try %d Requesting.. %02d", retry,
                        (int)((unsigned int)(100 * (now - start_time)) / timeout) % 3);
      text = GetApp()->game->text;
    } else {
      helpers2->sprintf(status, "Try %d Requesting.. ", retry);
      app3 = GetApp();
      text = app3->game->text;
      y = 100;
    }
    goto draw_status;
  }
}

int DownloadManager_RequireLevelFiles(DownloadManager *downloads, int allow_download) {
  int index;
  unsigned int level_number;

  if (GetApp()->game->level_number < 7) {
    index = 1;
    do {
      *(unsigned char *)((int)downloads + index + 60) = 0;
      index = (short)(index + 1);
    } while (index < 8);
  }
  level_number = GetApp()->game->level_number;
  switch (level_number) {
  default:
    break;
  case 0:
  case 1:
    downloads->file1_state = 2;
    downloads->file2_state = 2;
    downloads->files_required = 2;
    break;
  case 2:
  case 3:
    downloads->file1_state = 2;
    downloads->file3_state = 2;
    downloads->file4_state = 2;
    downloads->files_required = 3;
    break;
  case 4:
  case 5:
    downloads->file1_state = 2;
    downloads->file3_state = 2;
    downloads->file5_state = 2;
    downloads->file6_state = 2;
    downloads->files_required = 4;
    break;
  case 6:
    downloads->file1_state = 2;
    downloads->file3_state = 2;
    downloads->file5_state = 2;
    downloads->file7_state = 2;
    downloads->files_required = 4;
    break;
  }
  return DownloadManager_Update(downloads, allow_download, (LevelView *)level_number);
}

// Fetches any missing game data files one at a time, retrying a few times; says whether any are still missing.
int DownloadManager_Update(DownloadManager *downloads, int allow_download, LevelView *level) {
  char file_name[20];
  char number_text[20];
  char *name_pointer;
  int name;
  char url[100];
  int is_missing;
  int all_present;
  HttpDownloader *no_downloader;
  App *app;
  App *app2;
  int index;
  DownloadManager *entry;
  ResourceManager *resources;
  int is_cached;
  int name_chars;
  unsigned char present;
  int timeout;
  HttpDownloader *cleared;
  signed char retries;

  is_missing = 0;
  all_present = 1;
  no_downloader = NULL;
  if (allow_download != 0) {
    app = GetApp();
    if (VCALL(app->game->input, INPUT_IS_KEY_DOWN)(app->game->input, KEY_SOFT_RIGHT) != 0) {
    cancel:;
      downloads->retry_count = 0;
      Level_ChangeState(GetApp()->game->level, 29, 10);
      if (downloads->downloader != NULL) {
        HttpDownloader_Destroy(downloads->downloader, 1);
        downloads->downloader = no_downloader;
      }
      Game_QueueKeyRelease(GetApp()->game, KEY_CLEAR);
      return 0;
    }
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_CLEAR) != 0) {
      goto cancel;
    }
  }
  downloads->files_present = 0;
  index = 1;
  do {
    SPRINTF(number_text, "%d", index);
    STRCPY(file_name, "bio");
    STRCAT(file_name, number_text);
    STRCAT(file_name, ".dat");
    entry = (DownloadManager *)((int)downloads + index);
    if (entry->file_states == 2) {
      resources = GetApp()->game->resources;
      name_pointer = file_name;
      String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
      is_cached = ResourceManager_IsArchiveOpen(resources, (BoundingBox *)&name);
      name_chars = name;
      FREE(name_chars);
      if (is_cached != 0) {
        entry->file_states = 1;
        present = *(signed char *)&downloads->files_present;
        downloads->files_present = (signed char)(present + 1);
      } else {
        is_missing = 1;
        if (allow_download != 0) {
          if (downloads->downloader != NULL) {
            HttpDownloader_CheckTimeout(downloads->downloader, AEE_GETUPTIMEMS());
            if (HttpDownloader_GetState(downloads->downloader) != 2) {
              if (HttpDownloader_GetState(downloads->downloader) == 0) {
                STRCPY(url, downloads->base_url);
                STRCAT(url, number_text);
                HttpDownloader_Start(downloads->downloader, url, file_name, AEE_GETUPTIMEMS(), 6000);
                downloads->had_bad_file = 0;
                retries = 0;
                *(signed char *)&downloads->retry_count = retries;
              } else if (HttpDownloader_GetState(downloads->downloader) == 4) {
                DownloadManager_VerifyFiles(downloads);
                if (downloads->downloader != NULL) {
                  HttpDownloader_Destroy(downloads->downloader, 1);
                  downloads->downloader = NULL;
                }
                downloads->downloader = HttpDownloader_Create(NULL);
              } else if (HttpDownloader_GetState(downloads->downloader) == 3) {
                if (downloads->retry_count < 3) {
                  timeout = HttpDownloader_GetTimeout(downloads->downloader);
                  STRCPY(url, downloads->base_url);
                  STRCAT(url, number_text);
                  if (downloads->downloader != NULL) {
                    HttpDownloader_Destroy(downloads->downloader, 1);
                    downloads->downloader = NULL;
                  }
                  downloads->downloader = HttpDownloader_Create(NULL);
                  HttpDownloader_Start(downloads->downloader, url, file_name, AEE_GETUPTIMEMS(), timeout);
                  retries = (signed char)(downloads->retry_count + 1);
                  *(signed char *)&downloads->retry_count = retries;
                } else {
                  cleared = NULL;
                  downloads->retry_count = 0;
                  if (downloads->downloader != NULL) {
                    HttpDownloader_Destroy(downloads->downloader, 1);
                    downloads->downloader = cleared;
                  }
                  Game_SetState((GameState *)GetApp()->game, 4);
                  ScreenManager_ChangeScreen(GetApp()->game->screens, 4);
                }
              }
            }
          } else {
            downloads->downloader = HttpDownloader_Create(NULL);
          }
          all_present = 0;
        }
      }
    }
    index = (short)(index + 1);
  } while (index < 8);
  if (all_present != 0 && allow_download != 0) {
    Level_LeaveGame(GetApp()->game->level);
  }
  return is_missing;
}

void DownloadManager_VerifyFiles(DownloadManager *downloads) {
  char file_name[20];
  char number_text[20];
  char *cache_name_pointer;
  int cache_name;
  int name;
  char *name_pointer;
  int index;
  DownloadManager *entry;
  ResourceManager *resources;
  int is_cached;
  int cache_chars;
  int *file_system;
  int file;
  int open_chars;
  App *app;
  ResourceManager *loader;
  int load_chars;
  App *app2;
  int *remover;
  int remove_chars;

  downloads->bytes_needed = 0;
  index = 1;
  do {
    SPRINTF(number_text, "%d", index);
    STRCPY(file_name, "bio");
    STRCAT(file_name, number_text);
    STRCAT(file_name, ".dat");
    entry = (DownloadManager *)((int)downloads + index);
    if (entry->file_states == 2) {
      resources = GetApp()->game->resources;
      cache_name_pointer = file_name;
      String_CreateFromTextRef((String *)&cache_name, (ImageSource *)&cache_name_pointer, NULL);
      is_cached = ResourceManager_IsArchiveOpen(resources, (BoundingBox *)&cache_name);
      cache_chars = cache_name;
      FREE(cache_chars);
      if (is_cached == 0) {
        file_system = GetApp()->game->engine->files;
        name_pointer = file_name;
        String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
        file = VCALL(file_system, FILE_OPEN)(file_system, &name, 1);
        open_chars = name;
        FREE(open_chars);
        if (file != 0) {
          app = GetApp();
          if (VCALL(app->game->engine->files, FILE_GET_SIZE)(app->game->engine->files, file) ==
              *(int *)((int)downloads + index * 4 + 28)) {
            entry->file_states = 1;
            loader = GetApp()->game->resources;
            name_pointer = file_name;
            String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
            ResourceManager_AddArchive(loader, (String *)&name);
            load_chars = name;
            FREE(load_chars);
          } else {
            app2 = GetApp();
            VCALL(app2->game->engine->files, FILE_CLOSE)(app2->game->engine->files, file);
            remover = GetApp()->game->engine->files;
            name_pointer = file_name;
            String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
            VCALL(remover, 12)(remover, &name);
            remove_chars = name;
            FREE(remove_chars);
            downloads->had_bad_file = 1;
            downloads->retry_count = 0;
            Level_ChangeState(GetApp()->game->level, 29, 10);
            if (downloads->downloader != NULL) {
              HttpDownloader_Destroy(downloads->downloader, 1);
              downloads->downloader = NULL;
            }
          }
        }
      }
    }
    index = (short)(index + 1);
  } while (index < 8);
}

HttpDownloader *DownloadManager_Destroy(DownloadManager *downloads, int free_memory) {
  HttpDownloader *result;

  downloads->methods = (int)DownloadManager_methods;
  result = downloads->downloader;
  if (result != NULL) {
    HttpDownloader_Destroy(result, 1);
    downloads->downloader = NULL;
    result = NULL;
  }
  if (free_memory != 0) {
    return (HttpDownloader *)operator_delete((int)downloads);
  }
  return result;
}
