#ifndef HTTP_DOWNLOADER_H
#define HTTP_DOWNLOADER_H

#include "common.h"

class HttpDownloader {
public:
  HttpDownloader();
  ~HttpDownloader();

  int CheckTimeout(int now);
  int GetBytesReceived();
  int GetState();
  int GetTimeout();
  int GetTotalBytes();
  int OpenRequest(char *url);
  void Start(char *url, char *file_name, int start_time, int timeout);

  int state;
  Web *web;
  int reserved_8[2];
  Function callback;
  int reserved_14;
  int unknown_18;
  HttpDownloader *http_downloader;
  int reserved_20;
  Response *response;
  int reserved_28[2500];
  char *url;
  char file_name[16];
  int is_file_open;
  FileSystem *file_system;
  File *file;
  App *app;
  int bytes_received;
  int total_bytes;
  int timeout;
  int start_time;
  int is_storage_full;
};

struct Reader {
  Block149 *unknown_0;
};

struct ResponseMethods {
  int reserved_0;
  Function callback;
};

struct WebMethods {
  int reserved_0;
  Function callback;
  int reserved_8[4];
  Function callback_2;
};

struct Web {
  WebMethods *web_methods;
};

struct Response {
  ResponseMethods *response_methods;
};

struct Block63 {
  int reserved_0;
  Function callback;
  int reserved_8[3];
  Function callback_2;
};

struct File {
  Block63 *methods;
  Reader *reader;
  int unknown_8;
};

struct Block149 {
  int reserved_0[3];
  Function callback;
  Function callback_2;
};

File *HttpDownloader_HandleResponse(HttpDownloader *);
char *HttpDownloader_OnStatus(HttpDownloader *, unsigned int);

#endif
