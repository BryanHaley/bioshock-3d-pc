// Downloads files over the phone's network.

#include "bioshock.h"

HttpDownloader *HttpDownloader_Create(HttpDownloader *downloader) {
  App *app;

  if (downloader == NULL) {
    downloader = (HttpDownloader *)operator_new(10096);
    if (downloader == NULL) {
      downloader = NULL;
    } else {
      goto next_step;
    }
  } else {
  next_step:;
    app = GetApp();
    downloader->app = app;
    downloader->unknown_18 = (int)HttpDownloader_HandleResponse;
    downloader->http_downloader = downloader;
    app->shell->unknown_0->callback(app->shell, 0x1005000, &downloader->web);
    downloader->state = 0;
    downloader->url = NULL;
    downloader->app->shell->unknown_0->callback(downloader->app->shell, 0x1001003, &downloader->file_system);
    downloader->file = NULL;
    downloader->bytes_received = 0;
    downloader->is_storage_full = 0;
  }
  return downloader;
}

int HttpDownloader_CheckTimeout(HttpDownloader *downloader, int now) {
  if (downloader->state == 1 && (unsigned int)(now - downloader->start_time) >= *(unsigned int *)&downloader->timeout) {
    downloader->state = 3;
    return 0;
  }
  return 1;
}

int HttpDownloader_GetBytesReceived(HttpDownloader *downloader) { return downloader->bytes_received; }

int HttpDownloader_GetState(HttpDownloader *downloader) { return downloader->state; }

int HttpDownloader_GetTimeout(HttpDownloader *downloader) { return downloader->timeout; }

int HttpDownloader_GetTotalBytes(HttpDownloader *downloader) { return downloader->total_bytes; }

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
      if (HttpDownloader_OpenRequest(downloader, downloader->file_name) == 0) {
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

char *HttpDownloader_OnStatus(int *state, unsigned int status) {
  BrewHelpers *helpers;

  helpers = GET_HELPER();
  switch (status) {
  default:
    return "*dbgprintf-%d* %s:%d";
  case 1:
    helpers->dbgprintf("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 128);
    DBGPRINTF("** cancelled...");
    *state = 3;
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

int HttpDownloader_OpenRequest(HttpDownloader *downloader, char *url) {
  File *response;

  response = (File *)downloader->file_system->methods->release_offset(downloader->file_system, url, 4);
  downloader->file = response;
  if (response != NULL) {
    return 1;
  }
  return 0;
}

void HttpDownloader_Start(HttpDownloader *downloader, char *url, char *file_name, int start_time, int timeout) {
  FileSystem *file_system;
  MethodOffsets *methods;
  int remove;
  int error;
  int url_length;
  char *url_copy;

  downloader->is_storage_full = 0;
  downloader->is_file_open = 0;
  if (!(downloader->state == 2 || downloader->state == 1)) {
    if (downloader->web == NULL) {
      ((void (*)())downloader->app->shell->unknown_0->callback)(downloader->app->shell, 0x1005000, &downloader->web);
      if (downloader->web != NULL) {
        goto have_web;
      }
    } else {
    have_web:;
      if (downloader->file != NULL) {
        ((void (*)())downloader->file->methods->callback)(downloader->file);
        downloader->file = NULL;
      }
      if (downloader->file_system == NULL) {
        ((void (*)())downloader->app->shell->unknown_0->callback)(downloader->app->shell, 0x1001003,
                                                                  &downloader->file_system);
        if (downloader->file_system != NULL) {
          goto have_file_system;
        }
      } else {
      have_file_system:;
        if (downloader->file_system->methods->get_position_offset(downloader->file_system, file_name) == 0) {
          file_system = downloader->file_system;
          methods = file_system->methods;
          remove = methods->remove;
          ((void (*)())remove)(file_system, file_name);
        }
        error = downloader->file_system->methods->method(downloader->file_system);
        ((void (*)())GET_HELPER()->dbgprintf)("*dbgprintf-%d* %s:%d", 4, "..\\BREWSrc\\HttpDownloader.cpp", 290);
        ((void (*)())GET_HELPER()->dbgprintf)("Error Number = %d", error);
        if (error - 256 == 6) {
          downloader->is_storage_full = 1;
        }
        ((void (*)())GET_HELPER()->strcpy)(downloader->file_name, file_name);
        if (downloader->url != NULL) {
          ((void (*)())GET_HELPER()->free)(downloader->url);
          downloader->url = NULL;
        }
        url_length = STRLEN(url);
        url_copy = MALLOC(url_length + 1);
        downloader->url = url_copy;
        ((void (*)())GET_HELPER()->memmove)(url_copy, url, url_length);
        downloader->url[url_length] = 0;
        ((void (*)())downloader->web->web_methods->callback_2)(downloader->web, &downloader->response,
                                                               (int)downloader + 8, downloader->url, 0x20002,
                                                               downloader, 0x20003, HttpDownloader_OnStatus, 0);
        downloader->state = 1;
        downloader->bytes_received = 0;
        downloader->timeout = timeout;
        downloader->start_time = start_time;
      }
      goto done;
    }
  }
done:;
}

char *HttpDownloader_Destroy(HttpDownloader *downloader, int free_memory) {
  ResponseMethods *response_methods;
  WebMethods *web_methods;
  MethodOffsets *file_system_methods;
  char *result;
  BrewHelpers *helpers;

  if (downloader->callback != NULL) {
    downloader->callback((int)downloader + 8);
  }
  if (downloader->response != NULL) {
    response_methods = downloader->response->response_methods;
    response_methods->callback(downloader->response);
  }
  if (downloader->web != NULL) {
    web_methods = downloader->web->web_methods;
    web_methods->callback(downloader->web);
  }
  if (downloader->file != NULL) {
    downloader->file->methods->callback(downloader->file);
    downloader->file = NULL;
  }
  if (downloader->file_system != NULL) {
    file_system_methods = downloader->file_system->methods;
    file_system_methods->effect_offset(downloader->file_system);
  }
  result = downloader->url;
  if (result != NULL) {
    helpers = GET_HELPER();
    result = (char *)helpers->free(result);
  }
  if (free_memory != 0) {
    return (char *)operator_delete((int)downloader);
  }
  return result;
}
