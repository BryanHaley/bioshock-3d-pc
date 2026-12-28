// The game's own text compression (PPM), used for its data files.

#include "bioshock.h"

PpmModel::PpmModel(BoundingBox *coder) {
  this->coder = coder;
  escape_base = 0;
  escape_total = 0;
  symbol = 0;
  previous = 0;
  previous2 = 0;
  previous3 = 0;
}

void PpmModel::Clear() {
  int index;
  int row;
  int column;
  int symbol;
  PpmContext *totals;
  int pair;
  int bucket;

  index = 0;
  for (;;) {
    *(unsigned char *)((int)this + index + 32) = 0;
    if (index == 255) {
      break;
    }
    index++;
  }
  escape_base = 0;
  escape_total = 0;
  row = 0;
  do {
    column = 0;
    for (;;) {
      *(unsigned char *)((int)this + row * 256 + column + 296) = 0;
      if (column == 255) {
        break;
      }
      column++;
    }
    row++;
  } while (row != 256);
  symbol = 0;
  for (;;) {
    totals = (PpmContext *)((int)this + symbol * 4);
    totals->escape_count = 0;
    totals->symbol_total = 0;
    if (symbol == 255) {
      break;
    }
    symbol++;
  }
  pair = 0;
  for (;;) {
    *(int *)((int)this + pair * 12 + 0x10930) = 0;
    if (pair == 65535) {
      break;
    }
    pair++;
  }
  bucket = 0;
  for (;;) {
    *(int *)((int)this + bucket * 4 + 0xd092c) = 0;
    if (bucket == 65535) {
      break;
    }
    bucket++;
  }
}

void PpmModel::CountOrder0() {
  unsigned char old_count;
  char *counter;
  int escape_count;
  int escape_total;
  int index;
  PpmModel *entry;
  int halved;
  int escapes;

  old_count = *(signed char *)(symbol + (int)this + 32);
  counter = (char *)(symbol + (int)this);
  counter[32] = (signed char)(counter[32] + 1);
  if (old_count == 0) {
    escape_count = escape_base;
    escape_base = escape_count + 1;
    escape_total = this->escape_total;
    this->escape_total = escape_total + 1;
    return;
  }
  this->escape_total++;
  if (*(unsigned char *)(symbol + (int)this + 32) != 255) {
    return;
  }
  escape_base = 0;
  this->escape_total = 0;
  index = 0;
  for (;;) {
    entry = (PpmModel *)((int)this + index);
    halved = (unsigned int)entry->halved >> 1;
    entry->halved = (signed char)halved;
    if (halved != 0) {
      escapes = escape_base;
      escape_base = escapes + 1;
    }
    this->escape_total += entry->halved;
    if (index == 255) {
      break;
    }
    index++;
  }
}

void PpmModel::CountOrder1() {
  unsigned char old_count;
  Row *counter;
  PpmContext *row;
  PpmContext *row_again;
  int index;
  unsigned char *count_pointer;
  PpmContext *escape_row;
  int escapes;
  PpmContext *total_row;

  old_count = *(signed char *)((int)this + previous * 256 + symbol + 296);
  counter = (Row *)((int)this + previous * 256 + symbol);
  *(signed char *)&counter->unknown_128 = counter->unknown_128 + 1;
  row = (PpmContext *)((int)this + previous * 4);
  if (old_count == 0) {
    row->escape_count++;
    row_again = (PpmContext *)((int)this + previous * 4);
    row_again->symbol_total++;
    return;
  }
  row->symbol_total++;
  if (*(unsigned char *)((int)this + previous * 256 + symbol + 296) != 255) {
    return;
  }
  *(int *)((int)this + previous * 4 + 0x10128) = 0;
  *(int *)((int)this + previous * 4 + 0x10528) = 0;
  index = 0;
  for (;;) {
    count_pointer = (unsigned char *)((int)this + previous * 256 + index + 296);
    *(signed char *)count_pointer = (unsigned int)*count_pointer >> 1;
    if (*(unsigned char *)((int)this + previous * 256 + index + 296) != 0) {
      escape_row = (PpmContext *)((int)this + previous * 4);
      escapes = escape_row->escape_count;
      escape_row->escape_count = escapes + 1;
    }
    total_row = (PpmContext *)((int)this + previous * 4);
    total_row->symbol_total += *(unsigned char *)((int)this + previous * 256 + index + 296);
    if (index == 255) {
      break;
    }
    index++;
  }
}

void PpmModel::CountOrder2() {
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

  table = (PairTable *)((int)this + pair_key * 12);
  if (table->unknown_10930 == 0) {
    first_cell = NewSymbolCell();
    if (first_cell != NULL) {
      *(int *)((int)this + pair_key * 12 + 0x10930) = 1;
      *(int *)((int)this + pair_key * 12 + 0x1092c) = 1;
      *(int *)((int)this + pair_key * 12 + 0x10928) = (int)first_cell;
      first_cell->symbol = *(signed char *)&symbol;
      first_cell->count = 1;
      first_cell->next = NULL;
    }
  } else if (order != 2) {
    cell = table->symbol_cell;
    for (;;) {
      next_cell = cell->next;
      if (next_cell == NULL) {
        break;
      }
      cell = next_cell;
    }
    new_cell = NewSymbolCell();
    cell->next = new_cell;
    if (new_cell == NULL) {
      return;
    }
    new_cell->symbol = *(signed char *)&symbol;
    cell->next->count = 1;
    cell->next->next = NULL;
    total_entry = (PairTable *)((int)this + pair_key * 12);
    total_entry->total++;
    count_entry = (PairTable *)((int)this + pair_key * 12);
    count_entry->unknown_10930++;
  } else {
    symbol_count = &found_pair->unknown_1;
    *symbol_count = (signed char)(*symbol_count + 1);
    found_entry = (PairTable *)((int)this + pair_key * 12);
    total = found_entry->total + 1;
    found_entry->total = total;
    if (found_pair->unknown_1 == 255) {
      HalveOrder2Counts((int)this + 0xd0000, total);
      return;
    }
  }
}

void PpmModel_CountOrder2Packing(PpmModel *model, int key, int context) {
  SymbolCell *first_cell;
  unsigned char *symbol_count;
  PairTable *total_entry;
  int total;
  SymbolCell *new_cell;
  PairTable *count_entry;
  PairTable *escape_entry;

  if (*(int *)((int)model + model->pair_key * 12 + 0x10930) == 0) {
    first_cell = model->NewSymbolCell();
    if (first_cell != NULL) {
      *(int *)((int)model + model->pair_key * 12 + 0x10930) = 1;
      *(int *)((int)model + model->pair_key * 12 + 0x1092c) = 1;
      *(int *)((int)model + model->pair_key * 12 + 0x10928) = (int)first_cell;
      first_cell->symbol = *(signed char *)&model->symbol;
      first_cell->count = 1;
      first_cell->next = NULL;
    }
  } else if (model->order == 2) {
    symbol_count = &model->found_pair->unknown_1;
    *symbol_count = (signed char)(*symbol_count + 1);
    total_entry = (PairTable *)((int)model + model->pair_key * 12);
    total = total_entry->total + 1;
    total_entry->total = total;
    if (model->found_pair->unknown_1 == 255) {
      model->HalveOrder2Counts(total, context);
      return;
    }
  } else {
    new_cell = model->NewSymbolCell();
    if (new_cell == NULL) {
      return;
    }
    model->found_pair->symbol_cell = new_cell;
    new_cell->symbol = *(signed char *)&model->symbol;
    new_cell->count = 1;
    new_cell->next = NULL;
    count_entry = (PairTable *)((int)model + model->pair_key * 12);
    count_entry->total++;
    escape_entry = (PairTable *)((int)model + model->pair_key * 12);
    escape_entry->unknown_10930++;
  }
}

void PpmModel_CountOrder3(PpmModel *model, int key, int hash) {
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

  if (*(int *)((int)model + model->hash * 4 + 0xd092c) == 0) {
    context = model->NewContextCell(key, hash);
    if (context != NULL) {
      first_cell = model->NewSymbolCell();
      if (first_cell != NULL) {
        *(int *)((int)model + model->hash * 4 + 0xd092c) = (int)context;
      fill_context:;
        context->unknown_0 = 0;
        key_copy = model->key_copy;
        context->symbol_cell = first_cell;
        context->unknown_c = 1;
        context->key_copy = key_copy;
        context->unknown_10 = 1;
        first_cell->symbol = *(signed char *)&model->symbol;
        first_cell->count = 1;
        first_cell->next = NULL;
      }
    }
  } else if (model->order == 3) {
    symbol_count = &model->found_triple->unknown_1;
    *symbol_count = (signed char)(*symbol_count + 1);
    total_pointer = (int *)((int)model->triple_context + 12);
    total = *total_pointer + 1;
    *total_pointer = total;
    if (model->found_triple->unknown_1 == 255) {
      PpmModel_HalveCounts((int)model, total);
      return;
    }
  } else if (model->triple_context->unknown_4 == model->key_copy) {
    cell = model->triple_context->symbol_cell;
    for (;;) {
      next_cell = cell->next;
      if (next_cell == NULL) {
        break;
      }
      cell = next_cell;
    }
    new_cell = model->NewSymbolCell();
    if (new_cell == NULL) {
      return;
    }
    cell->next = new_cell;
    new_cell->symbol = *(signed char *)&model->symbol;
    new_cell->count = 1;
    new_cell->next = NULL;
    grown_total = (int *)((int)model->triple_context + 12);
    (*grown_total)++;
    grown_escape = (int *)((int)model->triple_context + 16);
    (*grown_escape)++;
  } else {
    context = model->NewContextCell(model->triple_context->unknown_4, model->key_copy);
    if (context == NULL) {
      return;
    }
    first_cell = model->NewSymbolCell();
    if (first_cell == NULL) {
      return;
    }
    model->triple_context->context_cell = context;
    goto fill_context;
  }
}

void PpmModel_CountOrder3Packing(PpmModel *model, int key, int hash) {
  ContextCell *context;
  SymbolCell *first_cell;
  unsigned char *symbol_count;
  int *total_pointer;
  int total;
  SymbolCell *new_cell;
  int *grown_total;
  int *grown_escape;
  int key_copy;

  if (*(int *)((int)model + model->hash * 4 + 0xd092c) == 0) {
    context = model->NewContextCell(key, hash);
    if (context != NULL) {
      first_cell = model->NewSymbolCell();
      if (first_cell != NULL) {
        *(int *)((int)model + model->hash * 4 + 0xd092c) = (int)context;
      fill_context:;
        context->unknown_0 = 0;
        key_copy = model->key_copy;
        context->symbol_cell = first_cell;
        context->unknown_c = 1;
        context->key_copy = key_copy;
        context->unknown_10 = 1;
        first_cell->symbol = *(signed char *)&model->symbol;
        first_cell->count = 1;
        first_cell->next = NULL;
      }
    }
  } else if (model->order == 3) {
    symbol_count = &model->found_triple->unknown_1;
    *symbol_count = (signed char)(*symbol_count + 1);
    total_pointer = (int *)((int)model->triple_context + 12);
    total = *total_pointer + 1;
    *total_pointer = total;
    if (model->found_triple->unknown_1 == 255) {
      PpmModel_HalveCounts((int)model, total);
      return;
    }
  } else if (model->triple_context->unknown_4 == model->key_copy) {
    new_cell = model->NewSymbolCell();
    if (new_cell == NULL) {
      return;
    }
    model->found_triple->symbol_cell = new_cell;
    new_cell->symbol = *(signed char *)&model->symbol;
    new_cell->count = 1;
    new_cell->next = NULL;
    grown_total = (int *)((int)model->triple_context + 12);
    (*grown_total)++;
    grown_escape = (int *)((int)model->triple_context + 16);
    (*grown_escape)++;
  } else {
    context = model->NewContextCell(model->key_copy, hash);
    if (context == NULL) {
      return;
    }
    first_cell = model->NewSymbolCell();
    if (first_cell == NULL) {
      return;
    }
    model->triple_context->context_cell = context;
    goto fill_context;
  }
}

void PpmModel::DecodeOrder0() {
  int total;
  unsigned int target;
  unsigned int sum;
  int index;
  int next;
  int symbol;
  char *base;
  unsigned char count;
  int low;

  total = escape_base + escape_total;
  this->total = total;
  target = coder->GetCumulativeFrequency(total);
  cumulative = target;
  if (target < *(unsigned int *)&escape_total) {
    sum = 0;
    index = 0;
    for (;;) {
      if (target < sum) {
        break;
      }
      next = index + 1;
      sum = *(unsigned char *)((int)this + index + 32) + sum;
      if (index == 255) {
        index = next;
        break;
      }
      index = next;
    }
    symbol = index - 1;
    this->symbol = symbol;
    base = (char *)(symbol + (int)this);
    count = *(signed char *)&base[32];
    frequency = count;
    low = sum - base[32];
    cumulative = low;
    coder->Update(this->total, low, count);
    order = 0;
  } else {
    EscapeOrder0((char *)escape_total);
    coder->Update(this->total, cumulative, frequency);
    this->symbol = -1;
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
    model->SetTotalOrder1(unused, unused2, other);
    target = model->coder->GetCumulativeFrequency(model->total);
    model->cumulative = target;
    symbol_total = *(int *)((int)model + model->previous * 4 + 0x10528);
    if (target >= symbol_total) {
      model->EscapeOrder1((char *)symbol_total);
      model->coder->Update(model->total, model->cumulative, model->frequency);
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
    model->coder->Update(model->total, low, count);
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
    model->SetTotalOrder2((char *)previous, unused2, other);
    target = model->coder->GetCumulativeFrequency(model->total);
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
      model->found_pair = (Block81 *)node;
      model->cumulative = low;
      model->coder->Update(model->total, low, count);
      model->order = 2;
    } else {
      model->EscapeOrder2((int)context + 0x10000, (char *)symbol_total);
      model->coder->Update(model->total, model->cumulative, model->frequency);
      goto not_found;
    }
  }
}

void PpmModel::DecodeOrder3() {
  unsigned int target;
  TripleSymbol *node;
  unsigned int sum;
  unsigned char count;
  int low;

  if (FindOrder3() == 0) {
  not_found:;
    symbol = -1;
  } else {
    target = coder->GetCumulativeFrequency(total);
    cumulative = target;
    if (target < *(unsigned int *)&((TripleContext *)triple_context)->total) {
      node = ((TripleContext *)triple_context)->symbols;
      sum = 0;
      for (;;) {
        sum = node->count + sum;
        if (target < sum) {
          break;
        }
        node = node->next;
      }
      count = *(signed char *)&node->count;
      frequency = count;
      low = sum - count;
      symbol = node->symbol;
      found_triple = (Block78 *)node;
      cumulative = low;
      coder->Update(total, low, count);
      order = 3;
    } else {
      EscapeOrder3((TripleContext *)triple_context, (char *)((TripleContext *)triple_context)->total);
      coder->Update(total, cumulative, frequency);
      goto not_found;
    }
  }
}

int PpmModel::EncodeOrder0() {
  int escape_count;
  int escape_total;
  int symbol;
  char *symbol_base;
  unsigned char count;
  int i;

  escape_count = escape_base;
  escape_total = this->escape_total;
  total = escape_count + escape_total;
  symbol = this->symbol;
  symbol_base = (char *)(symbol + (int)this);
  if (symbol_base[32] != 0) {
    order = 0;
    count = *(signed char *)&symbol_base[32];
    cumulative = 0;
    frequency = count;
    for (i = 0; symbol != i; i++) {
      cumulative += *(unsigned char *)((int)this + i + 32);
    }
    EncodeRange();
    return 1;
  }
  frequency = escape_count;
  cumulative = escape_total;
  EncodeRange();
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
  model->SetTotalOrder1(unused, unused2, model);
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
    model->EncodeRange();
    return 1;
  }
  totals = (PpmContext *)((int)model + model->previous * 4);
  model->cumulative = totals->symbol_total;
  model->frequency = totals->escape_count;
  model->EncodeRange();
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
  model->SetTotalOrder2((char *)previous, unused2, model);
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
    model->found_pair = (Block81 *)node;
    model->cumulative = context->total;
    model->frequency = context->escape;
    model->EncodeRange();
    return 0;
  }
  model->order = 2;
  model->found_pair = (Block81 *)node;
  model->frequency = node->count;
  model->EncodeRange();
  return 1;
}

int PpmModel::EncodeOrder3(char *unused) {
  TripleContext *context;
  TripleSymbol *node;
  int symbol;
  TripleSymbol *next;

  if (FindOrder3() == 0) {
    return 0;
  }
  context = (TripleContext *)triple_context;
  node = context->symbols;
  cumulative = 0;
  symbol = this->symbol;
  while (node->symbol != symbol) {
    cumulative += node->count;
    next = node->next;
    if (next != NULL) {
      node = next;
      continue;
    }
    found_triple = (Block78 *)node;
    cumulative = context->total;
    frequency = context->escape;
    EncodeRange();
    return 0;
  }
  order = 3;
  found_triple = (Block78 *)node;
  frequency = node->count;
  EncodeRange();
  return 1;
}

void PpmModel::EncodeRange() { coder->Encode(total, cumulative, frequency); }

void PpmModel::EscapeOrder0(char *unused) {
  int escape_count;
  int escape_total;

  escape_count = escape_base;
  frequency = escape_count;
  escape_total = this->escape_total;
  cumulative = escape_total;
  total = escape_count + escape_total;
}

void PpmModel::EscapeOrder1(char *unused) {
  PpmContext *totals;

  totals = (PpmContext *)((int)this + previous * 4);
  frequency = totals->escape_count;
  cumulative = totals->symbol_total;
  total = totals->escape_count + totals->symbol_total;
}

void PpmModel::EscapeOrder2(int unused, char *unused2) {
  PairContext *context;

  context = (PairContext *)((int)this + pair_key * 12);
  frequency = context->escape;
  cumulative = context->total;
}

void PpmModel::EscapeOrder3(TripleContext *unused, char *unused2) {
  TripleContext *context;

  context = (TripleContext *)triple_context;
  frequency = context->escape;
  cumulative = context->total;
}

int PpmModel::FindOrder3() {
  char *key;
  int hash;
  TripleContext *context;
  int escape;
  int total;
  TripleContext *next;

  key = (char *)(previous + previous2 * 256 + previous3 * 0x10000);
  hash = (unsigned int)((previous + previous2 * 128 + previous3 * 2048) * 0x10000) >> 16;
  this->hash = hash;
  key_copy = (int)key;
  context = (TripleContext *)*(int *)((int)this + hash * 4 + 0xd092c);
  if (context == NULL) {
    triple_context = NULL;
  } else {
    while (context->key != (int)key) {
      next = context->next;
      if (next != NULL) {
        context = next;
        continue;
      }
      triple_context = (Block80 *)context;
      return 0;
    }
    triple_context = (Block80 *)context;
    escape = context->escape;
    total = context->total;
    this->total = escape + total;
    return 1;
  }
  return 0;
}

void PpmModel::FreePools() {
  int index;
  PpmContext *slot;
  int symbol_block;
  BrewHelpers *helpers;
  int context_block;
  BrewHelpers *helpers2;

  index = 0;
  do {
    slot = (PpmContext *)((int)this + index * 4);
    symbol_block = slot->symbol_block;
    if (symbol_block != 0) {
      helpers = (BrewHelpers *)GET_HELPER();
      helpers->free(symbol_block);
    }
    context_block = slot->context_block;
    if (context_block != 0) {
      helpers2 = (BrewHelpers *)GET_HELPER();
      helpers2->free(context_block);
    }
    index++;
  } while (index != 100);
}

void PpmModel::HalveOrder2Counts(int unused, int unused2) {
  SymbolCell *node;
  int halved;
  PairTable *context;

  *(int *)((int)this + pair_key * 12 + 0x1092c) = 0;
  node = (SymbolCell *)*(int *)((int)this + pair_key * 12 + 0x10928);
  do {
    halved = (unsigned int)node->count >> 1;
    node->count = (signed char)halved;
    if (halved == 0) {
      node->count = 1;
    }
    context = (PairTable *)((int)this + pair_key * 12);
    context->total += node->count;
    node = node->next;
  } while (node != NULL);
}

void PpmModel::InitPools() {
  int index;
  PpmContext *slot;
  int symbol_memory;
  int context_memory;
  int symbol_start;

  index = 0;
  for (;;) {
    slot = (PpmContext *)((int)this + index * 4);
    slot->symbol_block = 0;
    slot->context_block = 0;
    if (index == 99) {
      break;
    }
    index++;
  }
  symbol_block_count = 1;
  context_block_count = 1;
  symbol_memory = (int)MALLOC(500000);
  symbol_next = (SymbolCell *)symbol_memory;
  if (symbol_memory != 0) {
    context_memory = (int)MALLOC(500000);
    context_next = (ContextCell *)context_memory;
    if (context_memory != 0) {
      symbol_start = (int)symbol_next;
      symbol_block = symbol_start;
      context_block = context_memory;
      context_end = context_memory + 500000;
      symbol_end = symbol_start + 500000;
      is_full = 0;
      goto done;
    }
  }
  is_full = 1;
done:;
}

ContextCell *PpmModel::NewContextCell(int unused, int unused2) {
  ContextCell *cell;
  ContextCell *block;

  if (is_full == 1) {
    return NULL;
  }
  cell = context_next;
  context_next = (ContextCell *)((int)cell + 20);
  if ((int)cell + 20 != context_end) {
    return cell;
  }
  if (context_block_count != 100) {
    block = (ContextCell *)MALLOC(500000);
    context_next = block;
    if (block != NULL) {
      *(int *)((int)this + context_block_count * 4 + 0x110ad8) = (int)block;
      context_end = (int)context_next + 500000;
      context_block_count++;
      return cell;
    }
  }
  is_full = 1;
  return NULL;
}

SymbolCell *PpmModel::NewSymbolCell() {
  SymbolCell *cell;
  SymbolCell *block;

  if (is_full == 1) {
    return NULL;
  }
  cell = symbol_next;
  symbol_next = (SymbolCell *)((int)cell + 8);
  if ((int)cell + 8 != symbol_end) {
    return cell;
  }
  if (symbol_block_count != 100) {
    block = (SymbolCell *)MALLOC(500000);
    symbol_next = block;
    if (block != NULL) {
      *(int *)((int)this + symbol_block_count * 4 + 0x110944) = (int)block;
      symbol_end = (int)symbol_next + 500000;
      symbol_block_count++;
      return cell;
    }
  }
  is_full = 1;
  return NULL;
}

void PpmModel::SetTotalOrder1(int unused, int unused2, PpmModel *other) {
  PpmContext *totals;

  totals = (PpmContext *)((int)this + previous * 4);
  total = totals->escape_count + totals->symbol_total;
}

void PpmModel::SetTotalOrder2(char *unused, int unused2, PpmModel *other) {
  PairContext *context;

  context = (PairContext *)((int)this + pair_key * 12);
  total = context->escape + context->total;
}

void PpmModel::UseFlatOdds() {
  cumulative = symbol;
  frequency = 1;
  total = 257;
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

  stream = new ByteStream();
  encoder = (BoundingBox *)operator new(20);
  encoder->Start((int)stream);
  model = new PpmModel(encoder);
  stream->data = source;
  stream->output = (char *)MALLOC(size * 2);
  model->InitPools();
  model->Clear();
  model->CountOrder0();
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
    if (model->EncodeOrder3((char *)symbol) == 0 && ((Function)PpmModel_EncodeOrder2)(model) == 0 &&
        ((Function)PpmModel_EncodeOrder1)(model) == 0 && model->EncodeOrder0() == 0) {
      model->UseFlatOdds();
      model->EncodeRange();
      model->order = 0;
    }
    switch ((unsigned int)model->order) {
    case 0:
      model->CountOrder0();
    case 1:
      model->CountOrder1();
    case 2:
      ((VoidFunction)PpmModel_CountOrder2Packing)(model);
    case 3:
      ((VoidFunction)PpmModel_CountOrder3Packing)(model);
      break;
    }
    index++;
    model->previous3 = model->previous2;
    model->previous2 = model->previous;
    model->previous = model->symbol;
  }
  RangeEncoder_Finish((RangeEncoder *)encoder);
  model->FreePools();
  MEMMOVE(destination, stream->output, stream->output_length);
  output = stream->output;
  compressed_size = stream->output_length;
  FREE(output);
  operator delete((void *)(int)stream);
  operator delete((void *)(int)encoder);
  operator delete((void *)(int)model);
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

  stream = new ByteStream();
  decoder = (BoundingBox *)operator new(20);
  model = new PpmModel(decoder);
  stream->data = source;
  stream->output = destination;
  MEMMOVE(source, source, size);
  model->InitPools();
  model->Clear();
  model->CountOrder0();
  position_pointer = &stream->position;
  *position_pointer = 4;
  stream->size = size;
  RangeDecoder_Start((RangeDecoder *)decoder, stream);
  remaining = output_size;
  for (;;) {
    if (remaining < 1) {
      break;
    }
    model->DecodeOrder3();
    if (model->symbol == -1) {
      ((VoidFunction)PpmModel_DecodeOrder2)(model);
      if (model->symbol == -1) {
        ((VoidFunction)PpmModel_DecodeOrder1)(model);
        if (model->symbol == -1) {
          model->DecodeOrder0();
          if (model->symbol == -1) {
            model->UseFlatOdds();
            value = decoder->GetCumulativeFrequency(model->total);
            model->cumulative = value;
            model->symbol = value;
            model->UseFlatOdds();
            decoder->Update(model->total, model->cumulative, model->frequency);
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
      model->CountOrder0();
    case 1:
      model->CountOrder1();
    case 2:
      model->CountOrder2();
    case 3:
      ((VoidFunction)PpmModel_CountOrder3)(model);
      break;
    }
    model->previous3 = model->previous2;
    model->previous2 = model->previous;
    model->previous = model->symbol;
    remaining--;
  }
  model->FreePools();
  operator delete((void *)(int)stream);
  operator delete((void *)(int)decoder);
  operator delete((void *)(int)model);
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
  ByteOutput_Put(encoder->output, (unsigned int)(*(int *)encoder * 512) >> 24);
}
