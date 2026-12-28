// Downloads files over the phone's network.

#include "bioshock.h"

HttpDownloader::HttpDownloader() {
  App *app;

  app = GetApp();
  this->app = app;
  unknown_18 = (int)HttpDownloader_HandleResponse;
  http_downloader = this;
  app->shell->unknown_0->callback(app->shell, 0x1005000, &web);
  state = 0;
  url = NULL;
  this->app->shell->unknown_0->callback(this->app->shell, 0x1001003, &file_system);
  file = NULL;
  bytes_received = 0;
  is_storage_full = 0;
}

int HttpDownloader::CheckTimeout(int now) {
  if (state == 1 && (unsigned int)(now - start_time) >= *(unsigned int *)&timeout) {
    state = 3;
    return 0;
  }
  return 1;
}

int HttpDownloader::GetBytesReceived() { return bytes_received; }

int HttpDownloader::GetState() { return state; }

int HttpDownloader::GetTimeout() { return timeout; }

int HttpDownloader::GetTotalBytes() { return total_bytes; }

// Takes in the next piece of a download, or closes it when it finishes or fails.
File *HttpDownloader_HandleResponse(HttpDownloader *downloader) {
  File *response;
  Reader *reader;
  int bytes_read;
  Function resume;
  File *no_response;
  File *result;
  int received;
  File *read_result;
  int error;
  File *log_result;

  response = (File *)((Function)AT(int, downloader->response->response_methods, 24))(downloader->response);
  reader = response->reader;
  if (reader == NULL) {
    return response;
  }
  bytes_read = reader->unknown_0->callback(reader, (int)downloader + 40, 10000);
  downloader->total_bytes = response->unknown_8;
  if (bytes_read == -2) {
    downloader->state = 2;
    resume = reader->unknown_0->callback_2;
    return (File *)resume(reader, (int)downloader + 8);
  }
  no_response = NULL;
  switch (bytes_read) {
  case 0:
    downloader->state = 4;
    if (downloader->file == NULL) {
      return downloader->file;
    }
    result = (File *)downloader->file->methods->callback(downloader->file);
    break;
  case -1:
    downloader->state = 3;
    if (downloader->file == NULL) {
      return downloader->file;
    }
    result = (File *)downloader->file->methods->callback(downloader->file);
    break;
  default:
    downloader->state = 2;
    reader->unknown_0->callback_2(reader, (int)downloader + 8);
    if (downloader->is_file_open == 0) {
      received = downloader->bytes_received;
      downloader->bytes_received = received + bytes_read;
    }
    if (downloader->bytes_received != 0) {
      if (downloader->file != NULL) {
      next_step:;
        downloader->bytes_received += bytes_read;
        read_result = (File *)downloader->file->methods->callback_2(downloader->file, (int)downloader + 40, bytes_read);
        if (read_result == NULL) {
          error = downloader->file_system->methods->method(downloader->file_system);
          DBGPRINTF("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 92);
          log_result = (File *)DBGPRINTF("Error Number = %d", error);
          if (error - 256 == 6) {
            downloader->is_storage_full = 1;
          }
          return log_result;
        }
        return read_result;
      }
      downloader->is_file_open = 1;
      if (downloader->OpenRequest(((char *)((int)downloader + 10044))) == 0) {
        downloader->state = 3;
        if (downloader->file == NULL) {
          return downloader->file;
        }
        result = (File *)downloader->file->methods->callback(downloader->file);
      } else {
        goto next_step_2;
      }
    } else {
    next_step_2:;
      if (downloader->file != NULL) {
        goto next_step;
      }
      downloader->state = 3;
      if (downloader->file == NULL) {
        return downloader->file;
      }
      result = (File *)downloader->file->methods->callback(downloader->file);
    }
    break;
  }
  downloader->file = no_response;
  return result;
}

char *HttpDownloader_OnStatus(HttpDownloader *state, unsigned int status) {
  BrewHelpers *helpers;

  helpers = (BrewHelpers *)GET_HELPER();
  switch (status) {
  default:
    return "*dbgprintf-%d* %s:%d";
  case 1:
    helpers->dbgprintf("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 128);
    DBGPRINTF("** cancelled...");
    *(int *)state = 3;
    return (char *)3;
  case 2:
    helpers->dbgprintf("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 133);
    return (char *)DBGPRINTF("** finding host...");
  case 3:
    helpers->dbgprintf("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 137);
    return (char *)DBGPRINTF("** connecting...");
  case 4:
    helpers->dbgprintf("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 141);
    return (char *)DBGPRINTF("** sending...");
  case 5:
    helpers->dbgprintf("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 145);
    return (char *)DBGPRINTF("** receiving...");
  case 6:
    helpers->dbgprintf("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 149);
    return (char *)DBGPRINTF("** redirect...");
  case 7:
    helpers->dbgprintf("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 153);
    return (char *)DBGPRINTF("** cache hit...");
  case 0:
    return "*dbgprintf-%d* %s:%d";
  }
}

int HttpDownloader::OpenRequest(char *url) {
  File *response;

  response = (File *)file_system->methods->release_offset(file_system, url, 4);
  file = response;
  if (response != NULL) {
    return 1;
  }
  return 0;
}

void HttpDownloader::Start(char *url, char *file_name, int start_time, int timeout) {
  FileSystem *file_system;
  MethodOffsets *methods;
  int remove;
  int error;
  int url_length;
  char *url_copy;

  is_storage_full = 0;
  is_file_open = 0;
  if (!(state == 2 || state == 1)) {
    if (web == NULL) {
      ((VoidFunction)app->shell->unknown_0->callback)(app->shell, 0x1005000, &web);
      if (web != NULL) {
        goto have_web;
      }
    } else {
    have_web:;
      if (file != NULL) {
        ((VoidFunction)file->methods->callback)(file);
        file = NULL;
      }
      if (this->file_system == NULL) {
        ((VoidFunction)app->shell->unknown_0->callback)(app->shell, 0x1001003, &this->file_system);
        if (this->file_system != NULL) {
          goto have_file_system;
        }
      } else {
      have_file_system:;
        if (this->file_system->methods->get_position_offset(this->file_system, file_name) == 0) {
          file_system = this->file_system;
          methods = file_system->methods;
          remove = methods->remove;
          ((VoidFunction)remove)(file_system, file_name);
        }
        error = this->file_system->methods->method(this->file_system);
        ((VoidFunction)GET_HELPER()->dbgprintf)("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 290);
        ((VoidFunction)GET_HELPER()->dbgprintf)("Error Number = %d", error);
        if (error - 256 == 6) {
          is_storage_full = 1;
        }
        ((VoidFunction)GET_HELPER()->strcpy)(((char *)((int)this + 10044)), file_name);
        if (this->url != NULL) {
          ((VoidFunction)GET_HELPER()->free)(this->url);
          this->url = NULL;
        }
        url_length = STRLEN(url);
        url_copy = (char *)MALLOC(url_length + 1);
        this->url = url_copy;
        ((VoidFunction)GET_HELPER()->memmove)(url_copy, url, url_length);
        this->url[url_length] = 0;
        ((VoidFunction)web->web_methods->callback_2)(web, &response, (int)this + 8, this->url, 0x20002, this, 0x20003,
                                                     (int)HttpDownloader_OnStatus, 0);
        state = 1;
        bytes_received = 0;
        this->timeout = timeout;
        this->start_time = start_time;
      }
      goto done;
    }
  }
done:;
}

HttpDownloader::~HttpDownloader() {
  ResponseMethods *response_methods;
  WebMethods *web_methods;
  MethodOffsets *file_system_methods;
  char *result;
  BrewHelpers *helpers;

  if (callback != NULL) {
    callback((int)this + 8);
  }
  if (response != NULL) {
    response_methods = response->response_methods;
    response_methods->callback(response);
  }
  if (web != NULL) {
    web_methods = web->web_methods;
    web_methods->callback(web);
  }
  if (file != NULL) {
    file->methods->callback(file);
    file = NULL;
  }
  if (file_system != NULL) {
    file_system_methods = file_system->methods;
    file_system_methods->effect_offset(file_system);
  }
  result = url;
  if (result != NULL) {
    helpers = (BrewHelpers *)GET_HELPER();
    result = (char *)helpers->free(result);
  }
}
