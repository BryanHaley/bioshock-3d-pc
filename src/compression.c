// The game's own text compression (PPM), used for its data files.

#include "bioshock.h"

PpmModel *PpmModel_Create(PpmModel *model, BoundingBox *coder) {
  if (model == NULL) {
    model = (PpmModel *)operator_new(0x110c80);
    if (model == NULL) {
      return model;
    }
  }
  model->coder = coder;
  model->escape_base = 0;
  model->escape_total = 0;
  model->symbol = 0;
  model->previous = 0;
  model->previous2 = 0;
  model->previous3 = 0;
  return model;
}

void PpmModel_Clear(PpmModel *model) {
  int index;
  int row;
  int column;
  int symbol;
  PpmContext *totals;
  int pair;
  int bucket;

  index = 0;
  for (;;) {
    *(unsigned char *)((int)model + index + 32) = 0;
    if (index == 255) {
      break;
    }
    index++;
  }
  model->escape_base = 0;
  model->escape_total = 0;
  row = 0;
  do {
    column = 0;
    for (;;) {
      *(unsigned char *)((int)model + row * 256 + column + 296) = 0;
      if (column == 255) {
        break;
      }
      column++;
    }
    row++;
  } while (row != 256);
  symbol = 0;
  for (;;) {
    totals = (PpmContext *)((int)model + symbol * 4);
    totals->escape_count = 0;
    totals->symbol_total = 0;
    if (symbol == 255) {
      break;
    }
    symbol++;
  }
  pair = 0;
  for (;;) {
    *(int *)((int)model + pair * 12 + 0x10930) = 0;
    if (pair == 65535) {
      break;
    }
    pair++;
  }
  bucket = 0;
  for (;;) {
    *(int *)((int)model + bucket * 4 + 0xd092c) = 0;
    if (bucket == 65535) {
      break;
    }
    bucket++;
  }
}

void PpmModel_CountOrder0(PpmModel *model) {
  unsigned char old_count;
  char *counter;
  int escape_count;
  int escape_total;
  int index;
  PpmModel *entry;
  int halved;
  int escapes;

  old_count = *(signed char *)(model->symbol + (int)model + 32);
  counter = (char *)(model->symbol + (int)model);
  counter[32] = (signed char)(counter[32] + 1);
  if (old_count == 0) {
    escape_count = model->escape_base;
    model->escape_base = escape_count + 1;
    escape_total = model->escape_total;
    model->escape_total = escape_total + 1;
    return;
  }
  model->escape_total++;
  if (*(unsigned char *)(model->symbol + (int)model + 32) != 255) {
    return;
  }
  model->escape_base = 0;
  model->escape_total = 0;
  index = 0;
  for (;;) {
    entry = (PpmModel *)((int)model + index);
    halved = (unsigned int)entry->halved >> 1;
    entry->halved = (signed char)halved;
    if (halved != 0) {
      escapes = model->escape_base;
      model->escape_base = escapes + 1;
    }
    model->escape_total += entry->halved;
    if (index == 255) {
      break;
    }
    index++;
  }
}

void PpmModel_CountOrder1(PpmModel *model) {
  unsigned char old_count;
  Row *counter;
  PpmContext *row;
  PpmContext *row_again;
  int index;
  unsigned char *count_pointer;
  PpmContext *escape_row;
  int escapes;
  PpmContext *total_row;

  old_count = *(signed char *)((int)model + model->previous * 256 + model->symbol + 296);
  counter = (Row *)((int)model + model->previous * 256 + model->symbol);
  *(signed char *)&counter->unknown_128 = counter->unknown_128 + 1;
  row = (PpmContext *)((int)model + model->previous * 4);
  if (old_count == 0) {
    row->escape_count++;
    row_again = (PpmContext *)((int)model + model->previous * 4);
    row_again->symbol_total++;
    return;
  }
  row->symbol_total++;
  if (*(unsigned char *)((int)model + model->previous * 256 + model->symbol + 296) != 255) {
    return;
  }
  *(int *)((int)model + model->previous * 4 + 0x10128) = 0;
  *(int *)((int)model + model->previous * 4 + 0x10528) = 0;
  index = 0;
  for (;;) {
    count_pointer = (unsigned char *)((int)model + model->previous * 256 + index + 296);
    *(signed char *)&*count_pointer = (unsigned int)*count_pointer >> 1;
    if (*(unsigned char *)((int)model + model->previous * 256 + index + 296) != 0) {
      escape_row = (PpmContext *)((int)model + model->previous * 4);
      escapes = escape_row->escape_count;
      escape_row->escape_count = escapes + 1;
    }
    total_row = (PpmContext *)((int)model + model->previous * 4);
    total_row->symbol_total += *(unsigned char *)((int)model + model->previous * 256 + index + 296);
    if (index == 255) {
      break;
    }
    index++;
  }
}

void PpmModel_CountOrder2(PpmStore *model) {
  PairTable *table;
  SymbolCell *first_cell;
  SymbolCell *cell;
  SymbolCell *next_cell;
  SymbolCell *new_cell;
  PairTable *total_entry;
  PairTable *count_entry;
  unsigned char *symbol_count;
  PairTable *found_entry;
  int total;

  table = (PairTable *)((int)model + model->pair_key * 12);
  if (table->unknown_10930 == 0) {
    first_cell = PpmModel_NewSymbolCell(model);
    if (first_cell != NULL) {
      *(int *)((int)model + model->pair_key * 12 + 0x10930) = 1;
      *(int *)((int)model + model->pair_key * 12 + 0x1092c) = 1;
      *(int *)((int)model + model->pair_key * 12 + 0x10928) = (int)first_cell;
      first_cell->symbol = model->unknown_10;
      first_cell->count = 1;
      first_cell->next = NULL;
    }
  } else if (model->unknown_c != 2) {
    cell = table->symbol_cell;
    for (;;) {
      next_cell = cell->next;
      if (next_cell == NULL) {
        break;
      }
      cell = next_cell;
    }
    new_cell = PpmModel_NewSymbolCell(model);
    cell->next = new_cell;
    if (new_cell == NULL) {
      return;
    }
    new_cell->symbol = model->unknown_10;
    cell->next->count = 1;
    cell->next->next = NULL;
    total_entry = (PairTable *)((int)model + model->pair_key * 12);
    total_entry->total++;
    count_entry = (PairTable *)((int)model + model->pair_key * 12);
    count_entry->unknown_10930++;
  } else {
    symbol_count = &model->unknown_d0928->unknown_1;
    *symbol_count = (signed char)(*symbol_count + 1);
    found_entry = (PairTable *)((int)model + model->pair_key * 12);
    total = found_entry->total + 1;
    found_entry->total = total;
    if (model->unknown_d0928->unknown_1 == 255) {
      PpmModel_HalveOrder2Counts(model, (int)model + 0xd0000, total);
      return;
    }
  }
}

void PpmModel_CountOrder2Packing(PpmStore *model, int key, int context) {
  SymbolCell *first_cell;
  unsigned char *symbol_count;
  PairTable *total_entry;
  int total;
  SymbolCell *new_cell;
  PairTable *count_entry;
  PairTable *escape_entry;

  if (*(int *)((int)model + model->pair_key * 12 + 0x10930) == 0) {
    first_cell = PpmModel_NewSymbolCell(model);
    if (first_cell != NULL) {
      *(int *)((int)model + model->pair_key * 12 + 0x10930) = 1;
      *(int *)((int)model + model->pair_key * 12 + 0x1092c) = 1;
      *(int *)((int)model + model->pair_key * 12 + 0x10928) = (int)first_cell;
      first_cell->symbol = model->unknown_10;
      first_cell->count = 1;
      first_cell->next = NULL;
    }
  } else if (model->unknown_c == 2) {
    symbol_count = &model->unknown_d0928->unknown_1;
    *symbol_count = (signed char)(*symbol_count + 1);
    total_entry = (PairTable *)((int)model + model->pair_key * 12);
    total = total_entry->total + 1;
    total_entry->total = total;
    if (model->unknown_d0928->unknown_1 == 255) {
      PpmModel_HalveOrder2Counts(model, total, context);
      return;
    }
  } else {
    new_cell = PpmModel_NewSymbolCell(model);
    if (new_cell == NULL) {
      return;
    }
    model->unknown_d0928->symbol_cell = new_cell;
    new_cell->symbol = model->unknown_10;
    new_cell->count = 1;
    new_cell->next = NULL;
    count_entry = (PairTable *)((int)model + model->pair_key * 12);
    count_entry->total++;
    escape_entry = (PairTable *)((int)model + model->pair_key * 12);
    escape_entry->unknown_10930++;
  }
}

void PpmModel_CountOrder3(PpmStore *model, int key, int hash) {
  ContextCell *context;
  SymbolCell *first_cell;
  unsigned char *symbol_count;
  int *total_pointer;
  int total;
  SymbolCell *cell;
  SymbolCell *next_cell;
  SymbolCell *new_cell;
  int *grown_total;
  int *grown_escape;
  int key_copy;

  if (*(int *)((int)model + model->unknown_110c74 * 4 + 0xd092c) == 0) {
    context = PpmModel_NewContextCell(model, key, hash);
    if (context != NULL) {
      first_cell = PpmModel_NewSymbolCell(model);
      if (first_cell != NULL) {
        *(int *)((int)model + model->unknown_110c74 * 4 + 0xd092c) = (int)context;
      fill_context:;
        context->unknown_0 = 0;
        key_copy = model->key_copy;
        context->symbol_cell = first_cell;
        context->unknown_c = 1;
        context->key_copy = key_copy;
        context->unknown_10 = 1;
        first_cell->symbol = model->unknown_10;
        first_cell->count = 1;
        first_cell->next = NULL;
      }
    }
  } else if (model->unknown_c == 3) {
    symbol_count = &model->unknown_110930->unknown_1;
    *symbol_count = (signed char)(*symbol_count + 1);
    total_pointer = (int *)((int)model->unknown_11092c + 12);
    total = *total_pointer + 1;
    *total_pointer = total;
    if (model->unknown_110930->unknown_1 == 255) {
      PpmModel_HalveCounts((int)model, total);
      return;
    }
  } else if (model->unknown_11092c->unknown_4 == model->key_copy) {
    cell = model->unknown_11092c->symbol_cell;
    for (;;) {
      next_cell = cell->next;
      if (next_cell == NULL) {
        break;
      }
      cell = next_cell;
    }
    new_cell = PpmModel_NewSymbolCell(model);
    if (new_cell == NULL) {
      return;
    }
    cell->next = new_cell;
    new_cell->symbol = model->unknown_10;
    new_cell->count = 1;
    new_cell->next = NULL;
    grown_total = (int *)((int)model->unknown_11092c + 12);
    (*grown_total)++;
    grown_escape = (int *)((int)model->unknown_11092c + 16);
    (*grown_escape)++;
  } else {
    context = PpmModel_NewContextCell(model, model->unknown_11092c->unknown_4, model->key_copy);
    if (context == NULL) {
      return;
    }
    first_cell = PpmModel_NewSymbolCell(model);
    if (first_cell == NULL) {
      return;
    }
    model->unknown_11092c->context_cell = context;
    goto fill_context;
  }
}

void PpmModel_CountOrder3Packing(PpmStore *model, int key, int hash) {
  ContextCell *context;
  SymbolCell *first_cell;
  unsigned char *symbol_count;
  int *total_pointer;
  int total;
  SymbolCell *new_cell;
  int *grown_total;
  int *grown_escape;
  int key_copy;

  if (*(int *)((int)model + model->unknown_110c74 * 4 + 0xd092c) == 0) {
    context = PpmModel_NewContextCell(model, key, hash);
    if (context != NULL) {
      first_cell = PpmModel_NewSymbolCell(model);
      if (first_cell != NULL) {
        *(int *)((int)model + model->unknown_110c74 * 4 + 0xd092c) = (int)context;
      fill_context:;
        context->unknown_0 = 0;
        key_copy = model->key_copy;
        context->symbol_cell = first_cell;
        context->unknown_c = 1;
        context->key_copy = key_copy;
        context->unknown_10 = 1;
        first_cell->symbol = model->unknown_10;
        first_cell->count = 1;
        first_cell->next = NULL;
      }
    }
  } else if (model->unknown_c == 3) {
    symbol_count = &model->unknown_110930->unknown_1;
    *symbol_count = (signed char)(*symbol_count + 1);
    total_pointer = (int *)((int)model->unknown_11092c + 12);
    total = *total_pointer + 1;
    *total_pointer = total;
    if (model->unknown_110930->unknown_1 == 255) {
      PpmModel_HalveCounts((int)model, total);
      return;
    }
  } else if (model->unknown_11092c->unknown_4 == model->key_copy) {
    new_cell = PpmModel_NewSymbolCell(model);
    if (new_cell == NULL) {
      return;
    }
    model->unknown_110930->symbol_cell = new_cell;
    new_cell->symbol = model->unknown_10;
    new_cell->count = 1;
    new_cell->next = NULL;
    grown_total = (int *)((int)model->unknown_11092c + 12);
    (*grown_total)++;
    grown_escape = (int *)((int)model->unknown_11092c + 16);
    (*grown_escape)++;
  } else {
    context = PpmModel_NewContextCell(model, model->key_copy, hash);
    if (context == NULL) {
      return;
    }
    first_cell = PpmModel_NewSymbolCell(model);
    if (first_cell == NULL) {
      return;
    }
    model->unknown_11092c->context_cell = context;
    goto fill_context;
  }
}

void PpmModel_DecodeOrder0(PpmModel *model) {
  int total;
  unsigned int target;
  unsigned int sum;
  int index;
  int next;
  int symbol;
  char *base;
  unsigned char count;
  int low;

  total = model->escape_base + model->escape_total;
  model->total = total;
  target = RangeDecoder_GetCumulativeFrequency(model->coder, total);
  model->cumulative = target;
  if (target < *(unsigned int *)&model->escape_total) {
    sum = 0;
    index = 0;
    for (;;) {
      if (target < sum) {
        break;
      }
      next = index + 1;
      sum = *(unsigned char *)((int)model + index + 32) + sum;
      if (index == 255) {
        index = next;
        break;
      }
      index = next;
    }
    symbol = index - 1;
    model->symbol = symbol;
    base = (char *)(symbol + (int)model);
    count = *(signed char *)&base[32];
    model->frequency = count;
    low = sum - base[32];
    model->cumulative = low;
    RangeDecoder_Update(model->coder, model->total, low, count);
    model->order = 0;
  } else {
    PpmModel_EscapeOrder0(model, (char *)model->escape_total);
    RangeDecoder_Update(model->coder, model->total, model->cumulative, model->frequency);
    model->symbol = -1;
  }
}

void PpmModel_DecodeOrder1(PpmModel *model, int unused, int unused2, PpmModel *other) {
  unsigned int target;
  unsigned int symbol_total;
  Row *row;
  unsigned int sum;
  int index;
  int next;
  int symbol;
  Row *entry;
  unsigned char count;
  int low;

  if (*(int *)((int)model + model->previous * 4 + 0x10128) == 0) {
  not_found:;
    model->symbol = -1;
  } else {
    PpmModel_SetTotalOrder1(model, unused, unused2, other);
    target = RangeDecoder_GetCumulativeFrequency(model->coder, model->total);
    model->cumulative = target;
    symbol_total = *(int *)((int)model + model->previous * 4 + 0x10528);
    if (target >= symbol_total) {
      PpmModel_EscapeOrder1(model, (char *)symbol_total);
      RangeDecoder_Update(model->coder, model->total, model->cumulative, model->frequency);
      goto not_found;
    }
    row = (Row *)((int)model + model->previous * 256);
    sum = 0;
    index = 0;
    for (;;) {
      if (target < sum) {
        break;
      }
      next = index + 1;
      sum = *(unsigned char *)((int)row + index + 296) + sum;
      if (index == 255) {
        index = next;
        break;
      }
      index = next;
    }
    symbol = index - 1;
    model->symbol = symbol;
    entry = (Row *)((int)row + symbol);
    count = *(signed char *)&entry->unknown_128;
    model->frequency = count;
    low = sum - entry->unknown_128;
    model->cumulative = low;
    RangeDecoder_Update(model->coder, model->total, low, count);
    model->order = 1;
  }
}

void PpmModel_DecodeOrder2(PpmModel *model, int unused, int unused2, PpmModel *other) {
  int previous;
  int key;
  unsigned int target;
  PairContext *context;
  unsigned int symbol_total;
  SymbolNode *node;
  unsigned int sum;
  unsigned char count;
  int low;

  previous = model->previous2;
  key = model->previous + previous * 256;
  model->pair_key = key;
  if (*(int *)((int)model + key * 12 + 0x10930) == 0) {
  not_found:;
    model->symbol = -1;
  } else {
    PpmModel_SetTotalOrder2(model, (char *)previous, unused2, other);
    target = RangeDecoder_GetCumulativeFrequency(model->coder, model->total);
    model->cumulative = target;
    context = (PairContext *)((int)model + model->pair_key * 12);
    symbol_total = context->total;
    if (target < symbol_total) {
      node = context->symbols;
      sum = 0;
      for (;;) {
        sum = node->count + sum;
        if (target < sum) {
          break;
        }
        node = node->next;
      }
      count = *(signed char *)&node->count;
      model->frequency = count;
      low = sum - count;
      model->symbol = node->symbol;
      model->found_pair = node;
      model->cumulative = low;
      RangeDecoder_Update(model->coder, model->total, low, count);
      model->order = 2;
    } else {
      PpmModel_EscapeOrder2(model, (int)context + 0x10000, (char *)symbol_total);
      RangeDecoder_Update(model->coder, model->total, model->cumulative, model->frequency);
      goto not_found;
    }
  }
}

void PpmModel_DecodeOrder3(PpmModel *model) {
  unsigned int target;
  TripleSymbol *node;
  unsigned int sum;
  unsigned char count;
  int low;

  if (PpmModel_FindOrder3(model) == 0) {
  not_found:;
    model->symbol = -1;
  } else {
    target = RangeDecoder_GetCumulativeFrequency(model->coder, model->total);
    model->cumulative = target;
    if (target < *(unsigned int *)&model->triple_context->total) {
      node = model->triple_context->symbols;
      sum = 0;
      for (;;) {
        sum = node->count + sum;
        if (target < sum) {
          break;
        }
        node = node->next;
      }
      count = *(signed char *)&node->count;
      model->frequency = count;
      low = sum - count;
      model->symbol = node->symbol;
      model->found_triple = node;
      model->cumulative = low;
      RangeDecoder_Update(model->coder, model->total, low, count);
      model->order = 3;
    } else {
      PpmModel_EscapeOrder3(model, model->triple_context, (char *)model->triple_context->total);
      RangeDecoder_Update(model->coder, model->total, model->cumulative, model->frequency);
      goto not_found;
    }
  }
}

int PpmModel_EncodeOrder0(PpmModel *model) {
  int escape_count;
  int escape_total;
  int symbol;
  char *symbol_base;
  unsigned char count;
  int i;

  escape_count = model->escape_base;
  escape_total = model->escape_total;
  model->total = escape_count + escape_total;
  symbol = model->symbol;
  symbol_base = (char *)(symbol + (int)model);
  if (symbol_base[32] != 0) {
    model->order = 0;
    count = *(signed char *)&symbol_base[32];
    model->cumulative = 0;
    model->frequency = count;
    for (i = 0; symbol != i; i++) {
      model->cumulative += *(unsigned char *)((int)model + i + 32);
    }
    PpmModel_EncodeRange(model);
    return 1;
  }
  model->frequency = escape_count;
  model->cumulative = escape_total;
  PpmModel_EncodeRange(model);
  return 0;
}

int PpmModel_EncodeOrder1(PpmModel *model, int unused, int unused2) {
  int symbol;
  Row *row;
  Row *row_entry;
  PpmContext *totals;
  int index;
  unsigned char count;
  int sum;

  if (*(int *)((int)model + model->previous * 4 + 0x10128) == 0) {
    return 0;
  }
  PpmModel_SetTotalOrder1(model, unused, unused2, model);
  symbol = model->symbol;
  row = (Row *)((int)model + model->previous * 256);
  row_entry = (Row *)((int)row + symbol);
  if (row_entry->unknown_128 != 0) {
    model->order = 1;
    model->frequency = row_entry->unknown_128;
    model->cumulative = 0;
    index = 0;
    while (symbol != index) {
      count = *(signed char *)((int)row + index + 296);
      sum = model->cumulative;
      index++;
      model->cumulative = sum + count;
    }
    PpmModel_EncodeRange(model);
    return 1;
  }
  totals = (PpmContext *)((int)model + model->previous * 4);
  model->cumulative = totals->symbol_total;
  model->frequency = totals->escape_count;
  PpmModel_EncodeRange(model);
  return 0;
}

int PpmModel_EncodeOrder2(PpmModel *model, int unused, int unused2) {
  int previous;
  int key;
  PairContext *context;
  SymbolNode *node;
  int symbol;
  SymbolNode *next;

  previous = model->previous2;
  key = model->previous + previous * 256;
  model->pair_key = key;
  if (*(int *)((int)model + key * 12 + 0x10930) == 0) {
    return 0;
  }
  PpmModel_SetTotalOrder2(model, (char *)previous, unused2, model);
  context = (PairContext *)((int)model + model->pair_key * 12);
  node = context->symbols;
  model->cumulative = 0;
  symbol = model->symbol;
  while (node->symbol != symbol) {
    model->cumulative += node->count;
    next = node->next;
    if (next != NULL) {
      node = next;
      continue;
    }
    model->found_pair = node;
    model->cumulative = context->total;
    model->frequency = context->escape;
    PpmModel_EncodeRange(model);
    return 0;
  }
  model->order = 2;
  model->found_pair = node;
  model->frequency = node->count;
  PpmModel_EncodeRange(model);
  return 1;
}

int PpmModel_EncodeOrder3(PpmModel *model, char *unused) {
  TripleContext *context;
  TripleSymbol *node;
  int symbol;
  TripleSymbol *next;

  if (PpmModel_FindOrder3(model) == 0) {
    return 0;
  }
  context = model->triple_context;
  node = context->symbols;
  model->cumulative = 0;
  symbol = model->symbol;
  while (node->symbol != symbol) {
    model->cumulative += node->count;
    next = node->next;
    if (next != NULL) {
      node = next;
      continue;
    }
    model->found_triple = node;
    model->cumulative = context->total;
    model->frequency = context->escape;
    PpmModel_EncodeRange(model);
    return 0;
  }
  model->order = 3;
  model->found_triple = node;
  model->frequency = node->count;
  PpmModel_EncodeRange(model);
  return 1;
}

void PpmModel_EncodeRange(PpmModel *model) {
  RangeEncoder_Encode(model->coder, model->total, model->cumulative, model->frequency);
}

void PpmModel_EscapeOrder0(PpmModel *model, char *unused) {
  int escape_count;
  int escape_total;

  escape_count = model->escape_base;
  model->frequency = escape_count;
  escape_total = model->escape_total;
  model->cumulative = escape_total;
  model->total = escape_count + escape_total;
}

void PpmModel_EscapeOrder1(PpmModel *model, char *unused) {
  PpmContext *totals;

  totals = (PpmContext *)((int)model + model->previous * 4);
  model->frequency = totals->escape_count;
  model->cumulative = totals->symbol_total;
  model->total = totals->escape_count + totals->symbol_total;
}

void PpmModel_EscapeOrder2(PpmModel *model, int unused, char *unused2) {
  PairContext *context;

  context = (PairContext *)((int)model + model->pair_key * 12);
  model->frequency = context->escape;
  model->cumulative = context->total;
}

void PpmModel_EscapeOrder3(PpmModel *model, TripleContext *unused, char *unused2) {
  TripleContext *context;

  context = model->triple_context;
  model->frequency = context->escape;
  model->cumulative = context->total;
}

int PpmModel_FindOrder3(PpmModel *model) {
  char *key;
  int hash;
  TripleContext *context;
  int escape;
  int total;
  TripleContext *next;

  key = (char *)(model->previous + model->previous2 * 256 + model->previous3 * 0x10000);
  hash = (unsigned int)((model->previous + model->previous2 * 128 + model->previous3 * 2048) * 0x10000) >> 16;
  model->hash = hash;
  model->triple_key = key;
  context = (TripleContext *)*(int *)((int)model + hash * 4 + 0xd092c);
  if (context == NULL) {
    model->triple_context = NULL;
  } else {
    while (context->key != (int)key) {
      next = context->next;
      if (next != NULL) {
        context = next;
        continue;
      }
      model->triple_context = context;
      return 0;
    }
    model->triple_context = context;
    escape = context->escape;
    total = context->total;
    model->total = escape + total;
    return 1;
  }
  return 0;
}

void PpmModel_FreePools(PpmModel *model) {
  int index;
  PpmContext *slot;
  int symbol_block;
  BrewHelpers *helpers;
  int context_block;
  BrewHelpers *helpers2;

  index = 0;
  do {
    slot = (PpmContext *)((int)model + index * 4);
    symbol_block = slot->symbol_block;
    if (symbol_block != 0) {
      helpers = GET_HELPER();
      helpers->free(symbol_block);
    }
    context_block = slot->context_block;
    if (context_block != 0) {
      helpers2 = GET_HELPER();
      helpers2->free(context_block);
    }
    index++;
  } while (index != 100);
}

void PpmModel_HalveOrder2Counts(PpmStore *model, int unused, int unused2) {
  SymbolCell *node;
  int halved;
  PairTable *context;

  *(int *)((int)model + model->pair_key * 12 + 0x1092c) = 0;
  node = (SymbolCell *)*(int *)((int)model + model->pair_key * 12 + 0x10928);
  do {
    halved = (unsigned int)node->count >> 1;
    node->count = (signed char)halved;
    if (halved == 0) {
      node->count = 1;
    }
    context = (PairTable *)((int)model + model->pair_key * 12);
    context->total += node->count;
    node = node->next;
  } while (node != NULL);
}

void PpmModel_InitPools(PpmModel *model) {
  int index;
  PpmContext *slot;
  int symbol_memory;
  int context_memory;
  int symbol_start;

  index = 0;
  for (;;) {
    slot = (PpmContext *)((int)model + index * 4);
    slot->symbol_block = 0;
    slot->context_block = 0;
    if (index == 99) {
      break;
    }
    index++;
  }
  model->symbol_block_count = 1;
  model->context_block_count = 1;
  symbol_memory = (int)MALLOC(500000);
  model->symbol_next = symbol_memory;
  if (symbol_memory != 0) {
    context_memory = (int)MALLOC(500000);
    model->context_next = context_memory;
    if (context_memory != 0) {
      symbol_start = model->symbol_next;
      model->symbol_block = symbol_start;
      model->context_block = context_memory;
      model->context_end = context_memory + 500000;
      model->symbol_end = symbol_start + 500000;
      model->is_full = 0;
      goto done;
    }
  }
  model->is_full = 1;
done:;
}

ContextCell *PpmModel_NewContextCell(PpmStore *model, int unused, int unused2) {
  ContextCell *cell;
  ContextCell *block;

  if (model->is_full == 1) {
    return NULL;
  }
  cell = model->context_next;
  model->context_next = (ContextCell *)((int)cell + 20);
  if ((int)cell + 20 != model->context_end) {
    return cell;
  }
  if (model->context_block_count != 100) {
    block = MALLOC(500000);
    model->context_next = block;
    if (block != NULL) {
      *(int *)((int)model + model->context_block_count * 4 + 0x110ad8) = (int)block;
      model->context_end = (int)model->context_next + 500000;
      model->context_block_count++;
      return cell;
    }
  }
  model->is_full = 1;
  return NULL;
}

SymbolCell *PpmModel_NewSymbolCell(PpmStore *model) {
  SymbolCell *cell;
  SymbolCell *block;

  if (model->is_full == 1) {
    return NULL;
  }
  cell = model->symbol_next;
  model->symbol_next = (SymbolCell *)((int)cell + 8);
  if ((int)cell + 8 != model->symbol_end) {
    return cell;
  }
  if (model->symbol_block_count != 100) {
    block = MALLOC(500000);
    model->symbol_next = block;
    if (block != NULL) {
      *(int *)((int)model + model->symbol_block_count * 4 + 0x110944) = (int)block;
      model->symbol_end = (int)model->symbol_next + 500000;
      model->symbol_block_count++;
      return cell;
    }
  }
  model->is_full = 1;
  return NULL;
}

void PpmModel_SetTotalOrder1(PpmModel *model, int unused, int unused2, PpmModel *other) {
  PpmContext *totals;

  totals = (PpmContext *)((int)model + model->previous * 4);
  model->total = totals->escape_count + totals->symbol_total;
}

void PpmModel_SetTotalOrder2(PpmModel *model, char *unused, int unused2, PpmModel *other) {
  PairContext *context;

  context = (PairContext *)((int)model + model->pair_key * 12);
  model->total = context->escape + context->total;
}

void PpmModel_UseFlatOdds(PpmModel *model) {
  model->cumulative = model->symbol;
  model->frequency = 1;
  model->total = 257;
}

// Squeezes a block of memory, guessing each byte from the three before it.
int Compress(int source, int destination, unsigned int size) {
  ByteStream *stream;
  BoundingBox *encoder;
  PpmModel *model;
  int count0;
  int count1;
  int count2;
  int count3;
  unsigned int index;
  char *output;
  int compressed_size;
  int symbol;

  stream = ByteStream_Create(NULL);
  encoder = operator_new(20);
  RangeEncoder_Start(encoder, (int)stream);
  model = PpmModel_Create(NULL, encoder);
  stream->data = source;
  stream->output = MALLOC(size * 2);
  PpmModel_InitPools(model);
  PpmModel_Clear(model);
  PpmModel_CountOrder0(model);
  count0 = stream->output_length;
  stream->output_length = count0 + 1;
  stream->output[count0] = (signed char)size;
  count1 = stream->output_length;
  stream->output_length = count1 + 1;
  stream->output[count1] = (signed char)(size * 0x10000 >> 24);
  count2 = stream->output_length;
  stream->output_length = count2 + 1;
  stream->output[count2] = (signed char)(size * 256 >> 24);
  count3 = stream->output_length;
  stream->output_length = count3 + 1;
  stream->output[count3] = (signed char)(size >> 24);
  MEMMOVE(stream->data, source, size);
  index = 0;
  while (index < size) {
    if ((int)stream->size != stream->position) {
      symbol = *(unsigned char *)(stream->data + stream->position);
      stream->position++;
    } else {
      symbol = 255;
    }
    model->symbol = symbol;
    if (PpmModel_EncodeOrder3(model, (char *)symbol) == 0 && ((Function)PpmModel_EncodeOrder2)(model) == 0 &&
        ((Function)PpmModel_EncodeOrder1)(model) == 0 && PpmModel_EncodeOrder0(model) == 0) {
      PpmModel_UseFlatOdds(model);
      PpmModel_EncodeRange(model);
      model->order = 0;
    }
    switch ((unsigned int)model->order) {
    case 0:
      PpmModel_CountOrder0(model);
    case 1:
      PpmModel_CountOrder1(model);
    case 2:
      ((void (*)())PpmModel_CountOrder2Packing)(model);
    case 3:
      ((void (*)())PpmModel_CountOrder3Packing)(model);
      break;
    }
    index++;
    model->previous3 = model->previous2;
    model->previous2 = model->previous;
    model->previous = model->symbol;
  }
  RangeEncoder_Finish((RangeEncoder *)encoder);
  PpmModel_FreePools(model);
  MEMMOVE(destination, stream->output, stream->output_length);
  output = stream->output;
  compressed_size = stream->output_length;
  FREE(output);
  operator_delete((int)stream);
  operator_delete((int)encoder);
  operator_delete((int)model);
  return compressed_size;
}

// Unpacks a block of memory that was squeezed by guessing each byte from the three before it.
int Decompress(int source, char *destination, AnyData *size, int output_size) {
  ByteStream *stream;
  BoundingBox *decoder;
  PpmModel *model;
  unsigned int remaining;
  int value;
  int position;
  int symbol;
  int *position_pointer;

  stream = ByteStream_Create(NULL);
  decoder = operator_new(20);
  model = PpmModel_Create(NULL, decoder);
  stream->data = source;
  stream->output = destination;
  MEMMOVE(source, source, size);
  PpmModel_InitPools(model);
  PpmModel_Clear(model);
  PpmModel_CountOrder0(model);
  position_pointer = &stream->position;
  *position_pointer = 4;
  stream->size = size;
  RangeDecoder_Start((RangeDecoder *)decoder, stream);
  remaining = output_size;
  for (;;) {
    if (remaining < 1) {
      break;
    }
    PpmModel_DecodeOrder3(model);
    if (model->symbol == -1) {
      ((void (*)())PpmModel_DecodeOrder2)(model);
      if (model->symbol == -1) {
        ((void (*)())PpmModel_DecodeOrder1)(model);
        if (model->symbol == -1) {
          PpmModel_DecodeOrder0(model);
          if (model->symbol == -1) {
            PpmModel_UseFlatOdds(model);
            value = RangeDecoder_GetCumulativeFrequency(decoder, model->total);
            model->cumulative = value;
            model->symbol = value;
            PpmModel_UseFlatOdds(model);
            RangeDecoder_Update(decoder, model->total, model->cumulative, model->frequency);
            model->order = 0;
          }
        }
      }
    }
    position = stream->output_length;
    symbol = model->symbol;
    stream->output_length = position + 1;
    stream->output[position] = (signed char)symbol;
    switch ((unsigned int)model->order) {
    case 0:
      PpmModel_CountOrder0(model);
    case 1:
      PpmModel_CountOrder1(model);
    case 2:
      PpmModel_CountOrder2((PpmStore *)model);
    case 3:
      ((void (*)())PpmModel_CountOrder3)(model);
      break;
    }
    model->previous3 = model->previous2;
    model->previous2 = model->previous;
    model->previous = model->symbol;
    remaining--;
  }
  PpmModel_FreePools(model);
  operator_delete((int)stream);
  operator_delete((int)decoder);
  operator_delete((int)model);
  return output_size;
}

void RangeEncoder_Finish(RangeEncoder *encoder) {
  unsigned int tail;

  RangeEncoder_Normalize((RangeEncoderState *)encoder);
  tail = encoder->low >> 23;
  if (tail > 255) {
    ByteOutput_Put(encoder->output, encoder->held_byte + 1);
    while (encoder->pending != 0) {
      ByteOutput_Put(encoder->output, 0);
      encoder->pending--;
    }
  } else {
    ByteOutput_Put(encoder->output, encoder->held_byte);
    while (encoder->pending != 0) {
      ByteOutput_Put(encoder->output, 255);
      encoder->pending--;
    }
  }
  ByteOutput_Put(encoder->output, tail & 255);
  ByteOutput_Put(encoder->output, (unsigned int)(*(int *)&*encoder * 512) >> 24);
}
