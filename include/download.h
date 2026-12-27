#ifndef DOWNLOAD_H
#define DOWNLOAD_H

#include "common.h"

struct DownloadManager {
  int methods;
  unsigned char retry_count;
  char reserved_5[3];
  HttpDownloader *downloader;
  unsigned char had_bad_file;
  char reserved_d[23];
  int unknown_24;
  int unknown_28;
  int unknown_2c;
  int unknown_30;
  int unknown_34;
  int unknown_38;
  unsigned char file_states;
  unsigned char file1_state;
  unsigned char file2_state;
  unsigned char file3_state;
  unsigned char file4_state;
  unsigned char file5_state;
  unsigned char file6_state;
  unsigned char file7_state;
  int free_space;
  char base_url[100];
  int bytes_needed;
  int has_counted_bytes;
  unsigned char files_required;
  unsigned char files_present;
  char reserved_b6[2];
  int unknown_b8;
};

extern const char DownloadManager_methods[];
extern const char empty_request_text[];
extern const char empty_percent_text[];

DownloadManager *DownloadManager_Create(DownloadManager *);
int DownloadManager_Cancel(DownloadManager *);
int DownloadManager_CountMissingBytes(DownloadManager *);
void DownloadManager_Draw(DownloadManager *);
int DownloadManager_RequireLevelFiles(DownloadManager *, int);
int DownloadManager_Update(DownloadManager *, int, LevelView *);
void DownloadManager_VerifyFiles(DownloadManager *);
HttpDownloader *DownloadManager_Destroy(DownloadManager *, int);

#endif
