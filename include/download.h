#ifndef DOWNLOAD_H
#define DOWNLOAD_H

#include "common.h"

class DownloadManager {
public:
  DownloadManager();
  virtual ~DownloadManager();

  int Cancel();
  int CountMissingBytes();
  void Draw();
  int RequireLevelFiles(int allow_download);
  int Update(int allow_download, Level *level);
  void VerifyFiles();

  unsigned char retry_count;
  char reserved_5[3];
  HttpDownloader *downloader;
  unsigned char had_bad_file;
  char reserved_d[3];
  int reserved_10[5];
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

#ifndef PC
extern const char DownloadManager_methods[];
extern const char empty_request_text[];
extern const char empty_percent_text[];
#endif

#endif
