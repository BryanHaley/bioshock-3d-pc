// The list of level files to download.

#include "bioshock.h"

DownloadManager::DownloadManager() {
  int file[68];
  int count;
  unsigned int i;
  int url_kind;
  App *app;

  downloader = new HttpDownloader();
  TextFile_Create((TextFile *)file);
  if (((TextFile *)file)->OpenFromDisk("bio3d.idx") != 0) {
    ((TextFile *)file)->NextLine();
    count = (int)((TextFile *)file)->ReadInt();
    for (i = 0; i < (unsigned int)(count & 255); i = (i + 1) & 255) {
      ((TextFile *)file)->NextLine();
      *(int *)((int)this + i * 4 + 32) = (int)((TextFile *)file)->ReadInt();
    }
  }
  ((TextFile *)file)->Destroy(0);
  TextFile_Create((TextFile *)file);
  if (((TextFile *)file)->OpenFromDisk("daturl.txt") != 0) {
    url_kind = (int)((TextFile *)file)->ReadInt() & 255;
    if (url_kind == 0) {
      ((TextFile *)file)->ReadLine(((char *)((int)this + 72)), 100);
      ((TextFile *)file)->NextLine();
    } else if (url_kind == 1) {
      ((TextFile *)file)->NextLine();
      ((TextFile *)file)->ReadLine(((char *)((int)this + 72)), 100);
    }
  } else {
    STRCPY(((char *)((int)this + 72)),
           "http://gcd.igstudios.in/pub/US/downloadfile.jsp\?gname=bioshock3d&model=Motov750&cid=");
    unknown_b8 = 0;
  }
  ((TextFile *)file)->Destroy(0);
  app = GetApp();
  free_space = app->game->engine->files->GetFreeSpace();
}

int DownloadManager::Cancel() {
  HttpDownloader *no_downloader;

  no_downloader = NULL;
  retry_count = 0;
  GetApp()->game->level->ChangeState(29, 10);
  if (downloader != NULL) {
    delete downloader;
    downloader = no_downloader;
  }
  return 0;
}

int DownloadManager::CountMissingBytes() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int name;
    char *name_pointer;
    char number_text[20];
    char file_name[20];
  } together;
  auto &name = together.name;
  auto &name_pointer = together.name_pointer;
  auto &number_text = together.number_text;
  auto &file_name = together.file_name;
#else
  char file_name[20];
  char number_text[20];
  char *name_pointer;
  int name;
#endif
  int counted;
  int index;
  DownloadManager *entry;
  ResourceManager *resources;
  int is_cached;
  int name_chars;
  int size;
  int total;

  counted = 1;
  bytes_needed = 0;
  index = 1;
  do {
    SPRINTF(number_text, "%d", index);
    STRCPY(file_name, "bio");
    STRCAT(file_name, number_text);
    STRCAT(file_name, ".dat");
    entry = (DownloadManager *)((int)this + index);
    if (entry->file_states == 2) {
      resources = GetApp()->game->resources;
      name_pointer = file_name;
      String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
      is_cached = resources->IsArchiveOpen((BoundingBox *)&name);
      name_chars = name;
      FREE(name_chars);
      if (is_cached == 0) {
        size = *(int *)((int)this + index * 4 + 28);
        total = bytes_needed;
        bytes_needed = total + size;
      } else {
        entry->file_states = 1;
      }
    }
    index = (short)(index + 1);
  } while (index < 8);
  has_counted_bytes = counted;
  return bytes_needed;
}

void DownloadManager::Draw() {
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
  app->game->sound->Stop();
  app2 = GetApp();
  screen_width = app2->game->renderer->GetWidth();
  GetApp()->game->text->DrawText("Cancel", screen_width - 40, 280, 16, 0);
  if (downloader == NULL) {
    return;
  }
  switch (downloader->GetState()) {
  case 2:
    received = downloader->GetBytesReceived();
    percent =
        (int)((unsigned int)(100 * received) / (unsigned int)downloader->GetTotalBytes() + 25 * files_present * 4) /
        files_required;
    memcpy(status, (void *)empty_percent_text, 100);
    helpers = (BrewHelpers *)GET_HELPER();
    if (GetApp()->game->level->is_download_debug_shown != 0) {
      helpers->sprintf(status, "Downloading.. %02d", percent);
      GetApp()->game->text->DrawText(status, 0, 290, 10, 1);
      text = GetApp()->game->text;
      status_text = downloader->url;
      y = 270;
    } else {
      helpers->sprintf(status, "Downloading(%02d)... ", percent);
      app3 = GetApp();
      text = app3->game->text;
      y = 100;
    draw_status:;
      status_text = status;
    }
    text->DrawText(status_text, 0, y, 10, 1);
    break;
  case 1:
    now = AEE_GETUPTIMEMS();
    start_time = downloader->GetTimeout();
    timeout = downloader->GetTimeout();
    memcpy(status, (void *)empty_request_text, 100);
    retry = *(signed char *)&retry_count;
    helpers2 = (BrewHelpers *)GET_HELPER();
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

int DownloadManager::RequireLevelFiles(int allow_download) {
  int index;
  unsigned int level_number;

  if (GetApp()->game->level_number < 7) {
    index = 1;
    do {
      *(unsigned char *)((int)this + index + 60) = 0;
      index = (short)(index + 1);
    } while (index < 8);
  }
  level_number = GetApp()->game->level_number;
  switch (level_number) {
  default:
    break;
  case 0:
  case 1:
    file1_state = 2;
    file2_state = 2;
    files_required = 2;
    break;
  case 2:
  case 3:
    file1_state = 2;
    file3_state = 2;
    file4_state = 2;
    files_required = 3;
    break;
  case 4:
  case 5:
    file1_state = 2;
    file3_state = 2;
    file5_state = 2;
    file6_state = 2;
    files_required = 4;
    break;
  case 6:
    file1_state = 2;
    file3_state = 2;
    file5_state = 2;
    file7_state = 2;
    files_required = 4;
    break;
  }
  return Update(allow_download, (Level *)level_number);
}

// Fetches any missing game data files one at a time, retrying a few times; says whether any are still missing.
int DownloadManager::Update(int allow_download, Level *level) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char url[100];
    int name;
    char *name_pointer;
    char number_text[20];
    char file_name[20];
  } together;
  auto &url = together.url;
  auto &name = together.name;
  auto &name_pointer = together.name_pointer;
  auto &number_text = together.number_text;
  auto &file_name = together.file_name;
#else
  char file_name[20];
  char number_text[20];
  char *name_pointer;
  int name;
  char url[100];
#endif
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
      retry_count = 0;
      GetApp()->game->level->ChangeState(29, 10);
      if (downloader != NULL) {
        delete downloader;
        downloader = no_downloader;
      }
      GetApp()->game->QueueKeyRelease(KEY_CLEAR);
      return 0;
    }
    app2 = GetApp();
    if (VCALL(app2->game->input, INPUT_IS_KEY_DOWN)(app2->game->input, KEY_CLEAR) != 0) {
      goto cancel;
    }
  }
  files_present = 0;
  index = 1;
  do {
    SPRINTF(number_text, "%d", index);
    STRCPY(file_name, "bio");
    STRCAT(file_name, number_text);
    STRCAT(file_name, ".dat");
    entry = (DownloadManager *)((int)this + index);
    if (entry->file_states == 2) {
      resources = GetApp()->game->resources;
      name_pointer = file_name;
      String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
      is_cached = resources->IsArchiveOpen((BoundingBox *)&name);
      name_chars = name;
      FREE(name_chars);
      if (is_cached != 0) {
        entry->file_states = 1;
        present = *(signed char *)&files_present;
        files_present = (signed char)(present + 1);
      } else {
        is_missing = 1;
        if (allow_download != 0) {
          if (downloader != NULL) {
            downloader->CheckTimeout(AEE_GETUPTIMEMS());
            if (downloader->GetState() != 2) {
              if (downloader->GetState() == 0) {
                STRCPY(url, ((char *)((int)this + 72)));
                STRCAT(url, number_text);
                downloader->Start(url, file_name, AEE_GETUPTIMEMS(), 6000);
                had_bad_file = 0;
                retries = 0;
                *(signed char *)&retry_count = retries;
              } else if (downloader->GetState() == 4) {
                VerifyFiles();
                if (downloader != NULL) {
                  delete downloader;
                  downloader = NULL;
                }
                downloader = new HttpDownloader();
              } else if (downloader->GetState() == 3) {
                if (retry_count < 3) {
                  timeout = downloader->GetTimeout();
                  STRCPY(url, ((char *)((int)this + 72)));
                  STRCAT(url, number_text);
                  if (downloader != NULL) {
                    delete downloader;
                    downloader = NULL;
                  }
                  downloader = new HttpDownloader();
                  downloader->Start(url, file_name, AEE_GETUPTIMEMS(), timeout);
                  retries = (signed char)(retry_count + 1);
                  *(signed char *)&retry_count = retries;
                } else {
                  cleared = NULL;
                  retry_count = 0;
                  if (downloader != NULL) {
                    delete downloader;
                    downloader = cleared;
                  }
                  GetApp()->game->SetState(4);
                  GetApp()->game->screens->ChangeScreen(4);
                }
              }
            }
          } else {
            downloader = new HttpDownloader();
          }
          all_present = 0;
        }
      }
    }
    index = (short)(index + 1);
  } while (index < 8);
  if (all_present != 0 && allow_download != 0) {
    GetApp()->game->level->LeaveGame();
  }
  return is_missing;
}

void DownloadManager::VerifyFiles() {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    char *name_pointer;
    int name;
    int cache_name;
    char *cache_name_pointer;
    char number_text[20];
    char file_name[20];
  } together;
  auto &name_pointer = together.name_pointer;
  auto &name = together.name;
  auto &cache_name = together.cache_name;
  auto &cache_name_pointer = together.cache_name_pointer;
  auto &number_text = together.number_text;
  auto &file_name = together.file_name;
#else
  char file_name[20];
  char number_text[20];
  char *cache_name_pointer;
  int cache_name;
  int name;
  char *name_pointer;
#endif
  int index;
  DownloadManager *entry;
  ResourceManager *resources;
  int is_cached;
  int cache_chars;
  FileManager *file_system;
  int file;
  int open_chars;
  App *app;
  ResourceManager *loader;
  int load_chars;
  App *app2;
  FileManager *remover;
  int remove_chars;

  bytes_needed = 0;
  index = 1;
  do {
    SPRINTF(number_text, "%d", index);
    STRCPY(file_name, "bio");
    STRCAT(file_name, number_text);
    STRCAT(file_name, ".dat");
    entry = (DownloadManager *)((int)this + index);
    if (entry->file_states == 2) {
      resources = GetApp()->game->resources;
      cache_name_pointer = file_name;
      String_CreateFromTextRef((String *)&cache_name, (ImageSource *)&cache_name_pointer, NULL);
      is_cached = resources->IsArchiveOpen((BoundingBox *)&cache_name);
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
              *(int *)((int)this + index * 4 + 28)) {
            entry->file_states = 1;
            loader = GetApp()->game->resources;
            name_pointer = file_name;
            String_CreateFromTextRef((String *)&name, (ImageSource *)&name_pointer, NULL);
            loader->AddArchive((String *)&name);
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
            had_bad_file = 1;
            retry_count = 0;
            GetApp()->game->level->ChangeState(29, 10);
            if (downloader != NULL) {
              delete downloader;
              downloader = NULL;
            }
          }
        }
      }
    }
    index = (short)(index + 1);
  } while (index < 8);
}

DownloadManager::~DownloadManager() {
  HttpDownloader *result;

  result = downloader;
  if (result != NULL) {
    delete result;
    downloader = NULL;
    result = NULL;
  }
}
