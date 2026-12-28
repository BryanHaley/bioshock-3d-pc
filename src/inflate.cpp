// Unpacks and packs zlib data.

#include "bioshock.h"

void IndexArray::AddMatch(int length, int distance) {
  int length_code;
  int length_base;
  int distance_code;
  int distance_base;

  length_code = Deflate_FindCodeIndex((int *)length_base_table, 29, length);
  length_base = *(int *)((int)length_base_table + length_code * 4);
  Append(length_code + 257);
  Append(length - length_base);
  distance_code = Deflate_FindCodeIndex((int *)distance_base_table, 30, distance);
  distance_base = *(int *)((int)distance_base_table + distance_code * 4);
  Append(distance_code);
  Append(distance - distance_base);
}

// Compresses data with Huffman tables built from how often each symbol appears.
void Deflate_CompressDynamic(DeflateSettings *settings, ByteArray *out, DataBuffer *data, DeflateSettings *unused) {
  IndexArray symbols;
  int literal_counts[4];
  int distance_counts[4];
  int literal_lengths[6];
  int literal_codes[4];
  int literal_tree[4];
  int distance_lengths[6];
  int distance_codes[4];
  int distance_tree[4];
  int bit_position;
  int all_lengths[4];
  int packed_lengths[4];
  int length_tree_lengths[6];
  int length_tree_codes[4];
  int length_tree[4];
  int length_counts[4];
  int ordered_lengths[4];
  unsigned int use_matching;
  int data_size;
  int data_bytes;
  unsigned int i;
  unsigned int literal_total;
  unsigned int distance_total;
  unsigned int j;
  unsigned int k;
  unsigned int m;
  unsigned int p;
  unsigned int order_index;
  int *ordered_source;
  int *ordered_target;
  int last_index;
  int *last_slot;
  int extra_codes;
  unsigned int q;
  unsigned int packed_index;
  int *code_symbol;
  int *code_bits;
  int *code_width;
  int *repeat_symbol;
  int *packed;
  int *extra_slot;
  int extra_bits;
  int *packed_zeros;
  int *zeros_slot;
  int *long_slot;
  int extra_width;
  int *ordered_slot;
  int *packed_slot;
  int *count_slot;
  int *counted;
  int *length_slot;
  int length_value;
  unsigned int repeats;
  int next_index;
  int *next_slot;
  unsigned int run_length;
  DataBuffer *extra_value;
  unsigned int leftover;
  unsigned int n;
  int *distance_length;
  int *literal_length;
  int *symbol_slot;
  int symbol;
  int *literal_count;
  int *distance_symbol;
  int *distance_count;
  DataBuffer *source;
  int *target;

  IndexArray_Create(&symbols);
  use_matching = settings->use_matching;
  if (use_matching != 0) {
    data_size = data->size;
    if (((ByteArray *)data)->IsEmpty() == 0) {
      data_bytes = *(int *)data;
    } else {
      data_bytes = 0;
    }
    symbols.EncodeMatches((DataBuffer *)data_bytes, data_size, settings->window_size);
  } else {
    for (; *(unsigned int *)&data->size > use_matching; use_matching++) {
      source = (DataBuffer *)(*(int *)data + use_matching);
      target = &symbols.data[use_matching];
      *target = *(unsigned char *)source;
    }
  }
  UintArray_CreateFilled((UintArray *)literal_counts, 286, 0);
  UintArray_CreateFilled((UintArray *)distance_counts, 30, 0);
  for (i = 0; *(unsigned int *)&symbols.count > i; i++) {
    symbol_slot = &symbols.data[i];
    symbol = *symbol_slot;
    literal_count = (int *)(*literal_counts + symbol * 4);
    (*literal_count)++;
    if (symbol > 256) {
      distance_symbol = &symbols.data[i + 2];
      i += 3;
      distance_count = (int *)(*distance_counts + *distance_symbol * 4);
      (*distance_count)++;
    }
  }
  AT(int, *literal_counts, 1024) = 1;
  UintArray_Create((UintArray *)literal_tree);
  UintArray_Create((UintArray *)literal_codes);
  UintArray_Create((UintArray *)literal_lengths);
  ((UintArray *)literal_tree)->BuildFromCounts((UintArray *)literal_counts, 15);
  UintArray_Create((UintArray *)distance_tree);
  UintArray_Create((UintArray *)distance_codes);
  UintArray_Create((UintArray *)distance_lengths);
  ((UintArray *)distance_tree)->BuildFromCounts((UintArray *)distance_counts, 15);
  bit_position = 0;
  BitStream_WriteBit(&bit_position, out, 1);
  BitStream_WriteBit(&bit_position, out, 0);
  BitStream_WriteBit(&bit_position, out, 1);
  UintArray_Create((UintArray *)all_lengths);
  literal_total = literal_lengths[5];
  distance_total = distance_lengths[5];
  if (literal_total > 286) {
    literal_total = 286;
  }
  if (distance_total > 30) {
    distance_total = 30;
  }
  for (j = 0; j < literal_total; j++) {
    literal_length = (int *)(*literal_lengths + j * 4);
    ((UintArray *)all_lengths)->Append(*literal_length);
  }
  for (k = 0; k < distance_total; k++) {
    distance_length = (int *)(*distance_lengths + k * 4);
    ((UintArray *)all_lengths)->Append(*distance_length);
  }
  UintArray_Create((UintArray *)packed_lengths);
  for (m = 0; *(unsigned int *)&all_lengths[1] > m; m++) {
    length_slot = (int *)(*all_lengths + m * 4);
    length_value = *length_slot;
    repeats = 0;
    for (;;) {
      next_index = m + repeats;
      if (*(unsigned int *)&all_lengths[1] <= (unsigned int)(next_index + 1)) {
        break;
      }
      next_slot = (int *)(*all_lengths + (next_index + 1) * 4);
      if (*next_slot != length_value) {
        break;
      }
      repeats++;
    }
    if (length_value == 0 && repeats >= 2) {
      run_length = repeats + 1;
      if (run_length <= 10) {
        ((UintArray *)packed_lengths)->Append(17);
        extra_value = (DataBuffer *)(run_length - 3);
      } else {
        if (run_length > 138) {
          run_length = 138;
        }
        ((UintArray *)packed_lengths)->Append(18);
        extra_value = (DataBuffer *)(run_length - 11);
      }
      ((UintArray *)packed_lengths)->Append((int)extra_value);
      m = m + run_length - 1;
    } else if (repeats >= 3) {
      ((UintArray *)packed_lengths)->Append(length_value);
      leftover = repeats % 6;
      for (n = 0; n < repeats / 6; n++) {
        ((UintArray *)packed_lengths)->Append(16);
        ((UintArray *)packed_lengths)->Append(3);
      }
      if (leftover < 3) {
        repeats -= leftover;
      } else {
        ((UintArray *)packed_lengths)->Append(16);
        ((UintArray *)packed_lengths)->Append(leftover - 3);
      }
      m += repeats;
    } else {
      ((UintArray *)packed_lengths)->Append(length_value);
    }
  }
  UintArray_Create((UintArray *)length_tree);
  UintArray_Create((UintArray *)length_tree_codes);
  UintArray_Create((UintArray *)length_tree_lengths);
  UintArray_Create((UintArray *)length_counts);
  ((UintArray *)length_counts)->ResizeFilled(19, 0);
  for (p = 0; *(unsigned int *)&packed_lengths[1] > p; p = p + (*(unsigned int *)counted >= 16) + 1) {
    packed_slot = (int *)(*packed_lengths + p * 4);
    count_slot = (int *)(*length_counts + *packed_slot * 4);
    (*count_slot)++;
    counted = (int *)(*packed_lengths + p * 4);
  }
  ((UintArray *)length_tree)->BuildFromCounts((UintArray *)length_counts, 7);
  UintArray_CreateSized((UintArray *)ordered_lengths, 19);
  order_index = 0;
  do {
    ordered_source = (int *)(*length_tree_lengths + *(int *)((int)code_length_order + order_index * 4) * 4);
    ordered_target = (int *)(*ordered_lengths + order_index * 4);
    order_index++;
    *ordered_target = *ordered_source;
  } while (order_index < 19);
  for (;;) {
    last_index = ordered_lengths[1] - 1;
    last_slot = (int *)(*ordered_lengths + last_index * 4);
    if (*last_slot != 0 || ordered_lengths[1] <= 0) {
      break;
    }
    if (ordered_lengths[1] <= 0) {
      continue;
    }
    ordered_lengths[1] = last_index;
  }
  extra_codes = ordered_lengths[1] - 4;
  BitStream_WriteBits(&bit_position, out, literal_total - 257, 5);
  BitStream_WriteBits(&bit_position, out, distance_total - 1, 5);
  BitStream_WriteBits(&bit_position, out, extra_codes, 4);
  for (q = 0; q < (unsigned int)(extra_codes + 4); q++) {
    ordered_slot = (int *)(*ordered_lengths + q * 4);
    BitStream_WriteBits(&bit_position, out, *ordered_slot, 3);
  }
  for (packed_index = 0; *(unsigned int *)&packed_lengths[1] > packed_index; packed_index++) {
    code_symbol = (int *)(*packed_lengths + packed_index * 4);
    code_bits = (int *)(*length_tree_codes + *code_symbol * 4);
    code_width = (int *)(*length_tree_lengths + *code_symbol * 4);
    BitStream_WriteBitsReversed(&bit_position, out, *code_bits, *code_width);
    repeat_symbol = (int *)(*packed_lengths + packed_index * 4);
    if (*repeat_symbol == 16) {
      packed = (int *)*packed_lengths;
      packed_index++;
      extra_slot = &packed[packed_index];
      extra_bits = *extra_slot;
      extra_width = 2;
      BitStream_WriteBits(&bit_position, out, extra_bits, extra_width);
    } else if (*repeat_symbol == 17) {
      packed_zeros = (int *)*packed_lengths;
      packed_index++;
      zeros_slot = &packed_zeros[packed_index];
      extra_bits = *zeros_slot;
      extra_width = 3;
      BitStream_WriteBits(&bit_position, out, extra_bits, extra_width);
    } else if (*repeat_symbol == 18) {
      packed_index++;
      long_slot = (int *)(*packed_lengths + packed_index * 4);
      extra_bits = *long_slot;
      extra_width = 7;
      BitStream_WriteBits(&bit_position, out, extra_bits, extra_width);
    }
  }
  Deflate_WriteSymbols(settings, &bit_position, out, &symbols, (UintArray *)literal_tree, (UintArray *)distance_tree);
  BitStream_WriteBitsReversed(&bit_position, out, AT(int, *literal_codes, 1024), AT(int, *literal_lengths, 1024));
  ((UintArray *)ordered_lengths)->Destroy(0);
  ((UintArray *)length_counts)->Destroy(0);
  ((UintArray *)length_tree)->Destroy2(0);
  ((UintArray *)packed_lengths)->Destroy(0);
  ((UintArray *)all_lengths)->Destroy(0);
  ((UintArray *)distance_tree)->Destroy2(0);
  ((UintArray *)literal_tree)->Destroy2(0);
  ((UintArray *)distance_counts)->Destroy(0);
  ((UintArray *)literal_counts)->Destroy(0);
  symbols.Destroy(0);
}

void Deflate_CompressFixed(DeflateSettings *settings, ByteArray *out, DataBuffer *data, DeflateSettings *unused) {
  int literal_lengths[6];
  int literal_codes[4];
  int literal_tree[4];
  int distance_lengths[6];
  int distance_codes[4];
  int distance_tree[4];
  int bit_position;
  IndexArray symbols;
  unsigned int i;
  DataBuffer *source;
  int *code;
  int *code_width;
  int data_size;
  int window_size;
  int data_bytes;

  UintArray_Create((UintArray *)literal_tree);
  UintArray_Create((UintArray *)literal_codes);
  UintArray_Create((UintArray *)literal_lengths);
  ((UintArray *)literal_tree)->BuildFixedLiteral();
  UintArray_Create((UintArray *)distance_tree);
  UintArray_Create((UintArray *)distance_codes);
  UintArray_Create((UintArray *)distance_lengths);
  ((UintArray *)distance_tree)->BuildFixedDistance();
  bit_position = 0;
  BitStream_WriteBit(&bit_position, out, 1);
  BitStream_WriteBit(&bit_position, out, 1);
  BitStream_WriteBit(&bit_position, out, 0);
  if (settings->use_matching == 0) {
    for (i = 0; *(unsigned int *)&data->size > i; i++) {
      source = (DataBuffer *)(*(int *)data + i);
      code = (int *)(*literal_codes + *(unsigned char *)source * 4);
      code_width = (int *)(*literal_lengths + *(unsigned char *)source * 4);
      BitStream_WriteBitsReversed(&bit_position, out, *code, *code_width);
    }
  } else {
    IndexArray_Create(&symbols);
    data_size = data->size;
    window_size = settings->window_size;
    if (((ByteArray *)data)->IsEmpty() == 0) {
      data_bytes = *(int *)data;
    } else {
      data_bytes = 0;
    }
    symbols.EncodeMatches((DataBuffer *)data_bytes, data_size, window_size);
    Deflate_WriteSymbols(settings, &bit_position, out, &symbols, (UintArray *)literal_tree, (UintArray *)distance_tree);
    symbols.Destroy(0);
  }
  BitStream_WriteBitsReversed(&bit_position, out, AT(int, *literal_codes, 1024), AT(int, *literal_lengths, 1024));
  ((UintArray *)distance_tree)->Destroy2(0);
  ((UintArray *)literal_tree)->Destroy2(0);
}

// Finds repeated stretches of data using hash chains and records them as back references.
void IndexArray::EncodeMatches(DataBuffer *data, unsigned int data_size, unsigned int window_size) {
  IntArrayList hash_chains;
  IntArray first_live;
  IntArray next_live;
  int hash_size;
  int reserved;
  unsigned int i;
  IntArray *chain_list;
  signed char inside_window;
  int hash;
  int window_start;
  IntArray *chain;
  int *first_slot;
  int *oldest;
  IntArray *next_chain;
  int *end_slot;
  unsigned int end_index;
  int *chain_data;
  int *end_entry;
  int *newest_slot;
  unsigned int max_length;
  unsigned int candidate;
  int *start_slot;
  int *candidate_slot;
  int match_position;
  int distance;
  unsigned int position;
  unsigned int length;
  unsigned int source_position;
  unsigned int best_length;
  int best_distance;
  unsigned int j;

  hash_size = hash_value_count;
  hash_chains.growth = 10;
  hash_chains.data = NULL;
  hash_chains.count = 0;
  hash_chains.capacity = 0;
  IntArray_Init(&first_live);
  first_live.capacity = 0;
  first_live.growth = 10;
  first_live.count = 0;
  first_live.data = NULL;
  reserved = IntArrayList_Reserve(&hash_chains, hash_size, &first_live);
  if (reserved == 0) {
    hash_chains.count = reserved;
    hash_chains.capacity = reserved;
  } else {
    hash_chains.count = hash_size;
  }
  window_start = 0;
  first_live.Destroy(0);
  IntArray_CreateFilled(&first_live, hash_value_count, 0);
  IntArray_CreateFilled(&next_live, hash_value_count, 0);
  for (i = 0; i < data_size; i++) {
    inside_window = i < window_size;
    if (!inside_window) {
      window_start = window_size;
    } else {
      window_start = i;
    }
    hash = (int)Deflate_HashTriple(data, data_size, i);
    hash_chains.data[hash].Append(i);
    for (;;) {
      chain = &hash_chains.data[hash];
      first_slot = &first_live.data[hash];
      oldest = &chain->data[*first_slot];
      if (*(unsigned int *)oldest >= i - window_start) {
        break;
      }
      (*first_slot)++;
    }
    for (;;) {
      next_chain = &hash_chains.data[hash];
      end_slot = &next_live.data[hash];
      end_index = *end_slot;
      chain_data = next_chain->data;
      hash_chains.chain_data = chain_data;
      end_entry = &chain_data[end_index];
      if (*(unsigned int *)end_entry >= i) {
        break;
      }
      *end_slot = end_index + 1;
    }
    newest_slot = &next_live.data[hash];
    max_length = max_match_length;
    candidate = *newest_slot - 1;
    start_slot = &first_live.data[hash];
    hash_chains.unknown_10 = *start_slot;
    best_length = 0;
    best_distance = 0;
    for (;;) {
      length = best_length;
      distance = best_distance;
      if (*(unsigned int *)&hash_chains.unknown_10 > candidate) {
        break;
      }
      length = best_length;
      distance = best_distance;
      if (end_index <= candidate) {
        break;
      }
      candidate_slot = &hash_chains.chain_data[candidate];
      match_position = *candidate_slot;
      distance = i - match_position;
      position = i;
      length = 0;
      source_position = match_position;
      for (; position < data_size &&
             *(unsigned char *)((int)data + match_position) == *(unsigned char *)((int)data + position) &&
             length < max_length;
           position++) {
        if (source_position >= i) {
          source_position -= distance;
        }
        length++;
        match_position++;
      }
      if (length > best_length) {
        window_start = distance;
        best_length = length;
        best_distance = distance;
        if (length == max_length) {
          break;
        }
      }
      candidate--;
      window_start = distance;
    }
    if (length < 3) {
      Append(*(unsigned char *)((int)data + i));
    } else {
      AddMatch(length, distance);
      for (j = 0; j < length - 1; j++) {
        i++;
        (&hash_chains.data[(int)Deflate_HashTriple(data, data_size, i)])->Append(i);
      }
    }
  }
  next_live.Destroy(0);
  first_live.Destroy(0);
  if (hash_chains.data != NULL) {
    chain_list = hash_chains.data;
    FREE(chain_list);
    hash_chains.data = NULL;
  }
}

void IndexArray::EncodeMatchesSlow(Data *data, unsigned int data_size, unsigned int window_size) {
  unsigned int i;
  int next_position;
  unsigned int max_distance;
  unsigned int max_length;
  unsigned int distance;
  unsigned int match_start;
  int match_position;
  unsigned int position;
  unsigned int length;
  unsigned int best_length;
  int best_distance;

  for (i = 0; i < data_size; i++) {
    next_position = i + 1;
    if (i >= window_size) {
      max_distance = window_size;
    } else {
      max_distance = i;
    }
    max_length = max_match_length;
    distance = 1;
    best_length = 0;
    best_distance = 0;
    for (;;) {
      if (distance >= max_distance) {
        length = best_length;
        distance = best_distance;
        break;
      }
      match_start = i - distance;
      if (*(unsigned char *)((int)data + match_start) == *(unsigned char *)((int)data + i)) {
        match_position = match_start + 1;
        position = next_position;
        length = 1;
        for (; position < data_size &&
               *(unsigned char *)((int)data + match_position) == *(unsigned char *)((int)data + position) &&
               length < max_length;
             position++) {
          if (match_start >= i) {
            match_start -= distance;
          }
          length++;
          match_position++;
        }
        if (length > best_length) {
          best_length = length;
          best_distance = distance;
          if (length == max_length) {
            break;
          }
        }
      }
      distance++;
    }
    if (length < 3) {
      Append(*(unsigned char *)((int)data + i));
    } else {
      AddMatch(length, distance);
      i = i + length - 1;
    }
  }
}

int Deflate_FindCodeIndex(int *bases, int count, unsigned int value) {
  int last;
  unsigned int high;
  unsigned int low;
  int middle;

  last = count - 1;
  high = last;
  low = 1;
  while (low <= high) {
    middle = (low + high) >> 1;
    if (*(unsigned int *)&bases[middle] <= value) {
      low = middle + 1;
      continue;
    }
    if (*(unsigned int *)((int)bases + middle * 4 - 4) > value) {
      high = middle - 1;
      continue;
    }
    return middle - 1;
  }
  return last;
}

DataBuffer *Deflate_HashTriple(DataBuffer *data, unsigned int data_size, unsigned int position) {
  signed char inside;
  unsigned int count;
  int shift;
  unsigned int offset;
  unsigned char value;
  unsigned int hash;

  inside = position < data_size;
  if (!inside) {
    data = NULL;
    return data;
  }
  count = hash_byte_count;
  if (position + count >= data_size) {
    count = data_size - position;
  }
  shift = hash_shift;
  offset = 0;
  hash = 0;
  for (; offset < count; offset++) {
    value = *(signed char *)((int)data + (position + offset));
    hash ^= value << offset * shift;
  }
  return (DataBuffer *)(hash % *(unsigned int *)&hash_value_count);
}

void Deflate_Store(DeflateSettings *settings, ByteArray *out, DataBuffer *data, DeflateSettings *unused) {
  int full_blocks;
  unsigned int block;
  int is_last;
  unsigned int position;
  unsigned int block_size;
  int inverted_size;
  DataBuffer *source;
  unsigned int copied;

  full_blocks = (int)(data->size + ((unsigned int)(data->size >> 31) >> 16)) >> 16;
  block = 0;
  position = 0;
  for (; block < (unsigned int)(full_blocks + 1); block++) {
    if (full_blocks == block) {
      is_last = 1;
    } else {
      is_last = 0;
    }
    out->Append(is_last & 255);
    block_size = data->size - position;
    if (block_size >= 65535) {
      block_size = 65535;
    }
    inverted_size = 255 - block_size - 256;
    out->Append(block_size & 255);
    out->Append(block_size * 0x10000 >> 24);
    out->Append(inverted_size & 255);
    out->Append((unsigned int)(inverted_size << 16) >> 24);
    copied = 0;
    do {
      if (*(unsigned int *)&data->size <= position) {
        break;
      }
      source = (DataBuffer *)(*(int *)data + position);
      out->Append(*(unsigned char *)source);
      copied++;
      position++;
    } while (copied < 65535);
  }
}

void Deflate_WriteSymbols(DeflateSettings *settings, int *bit_position, ByteArray *out, IndexArray *symbols,
                          UintArray *literal_tree, UintArray *distance_tree) {
  unsigned int i;
  int *symbol_slot;
  int symbol;
  int *code;
  int *code_width;
  int *length_extra;
  int *distance_slot;
  int distance_symbol;
  int *distance_code;
  int *distance_width;
  int *distance_extra;

  for (i = 0; *(unsigned int *)&symbols->count > i; i++) {
    symbol_slot = &symbols->data[i];
    symbol = *symbol_slot;
    code = &AT(int *, literal_tree, 16)[symbol];
    code_width = &AT(int *, literal_tree, 32)[symbol];
    BitStream_WriteBitsReversed(bit_position, out, *code, *code_width);
    if (symbol > 256) {
      length_extra = &symbols->data[i + 1];
      BitStream_WriteBits(bit_position, out, *length_extra,
                          *(int *)((int)length_extra_bits_table + (symbol - 257) * 4));
      distance_slot = &symbols->data[i + 2];
      distance_symbol = *distance_slot;
      distance_code = &AT(int *, distance_tree, 16)[distance_symbol];
      distance_width = &AT(int *, distance_tree, 32)[distance_symbol];
      BitStream_WriteBitsReversed(bit_position, out, *distance_code, *distance_width);
      i += 3;
      distance_extra = &symbols->data[i];
      BitStream_WriteBits(bit_position, out, *distance_extra,
                          *(int *)((int)distance_extra_bits_table + distance_symbol * 4));
    }
  }
}

int UintArray::AssignCodes() {
  int length_counts[4];
  int next_codes[4];
  unsigned int symbol;
  int *length_slot;
  int length;
  int *count_data;
  int *count_slot;
  int count;
  unsigned int i;
  unsigned int j;
  int error;
  int *symbol_length;
  int *next_slot;
  int code;
  int *code_slot;
  int previous;
  int *previous_code;
  int *previous_count;
  int *this_code;

  ((UintArray *)(int **)((int)this + 16))->SetSize(AT(int, this, 52));
  UintArray_CreateFilled((UintArray *)length_counts, AT(int, this, 48) + 1, 0);
  UintArray_CreateFilled((UintArray *)next_codes, AT(int, this, 48) + 1, 0);
  symbol = 0;
  while (*(unsigned int *)(int *)((int)this + 52) > symbol) {
    length_slot = &AT(int *, this, 32)[symbol];
    length = *length_slot;
    count_data = (int *)*length_counts;
    symbol++;
    count_slot = &count_data[length];
    count = *count_slot;
    *count_slot = count + 1;
  }
  for (i = 1; *(unsigned int *)(int *)((int)this + 48) >= i; i++) {
    previous = i - 1;
    previous_code = (int *)(*next_codes + previous * 4);
    previous_count = (int *)(*length_counts + previous * 4);
    this_code = (int *)(*next_codes + i * 4);
    *this_code = (*previous_code + *previous_count) * 2;
  }
  for (j = 0; *(unsigned int *)(int *)((int)this + 52) > j; j++) {
    symbol_length = &AT(int *, this, 32)[j];
    if (*symbol_length != 0) {
      next_slot = (int *)(*next_codes + *symbol_length * 4);
      code = *next_slot;
      *next_slot = code + 1;
      code_slot = &AT(int *, this, 16)[j];
      *code_slot = code;
    }
  }
  error = BuildLookup((DataBuffer *)AT(int, this, 52));
  ((UintArray *)next_codes)->Destroy(0);
  ((UintArray *)length_counts)->Destroy(0);
  return error;
}

HuffmanNode *HuffmanTree_Build(Inflater *inflater, unsigned int symbol_count, int *lengths, int *codes) {
  HuffmanNode *root;
  unsigned int i;
  int length;
  unsigned int mask;
  unsigned int depth;
  HuffmanNode *node;

  root = new HuffmanNode();
  for (i = 0; i < symbol_count; i++) {
    length = lengths[i];
    if (length != 0) {
      mask = 1 << (length - 1);
      depth = 0;
      node = root;
      for (; *(unsigned int *)&lengths[i] > depth; depth++) {
        if ((codes[i] & mask) != 0) {
          if (node->one_child == NULL) {
            node->one_child = new HuffmanNode();
          }
          node = node->one_child;
        } else {
          if (node->zero_child == NULL) {
            node->zero_child = (HuffmanNode *)(int)new HuffmanNode();
          }
          node = node->zero_child;
        }
        mask >>= 1;
      }
      node->symbol = i;
    }
  }
  return root;
}

int UintArray::BuildFixedDistance() {
  int lengths[4];
  unsigned int index;
  int *length_slot;
  int error;

  UintArray_CreateSized((UintArray *)lengths, 32);
  index = 0;
  do {
    length_slot = (int *)(*lengths + index * 4);
    index++;
    *length_slot = 5;
  } while (index < 32);
  error = BuildFromLengths((UintArray *)lengths, 15);
  ((UintArray *)lengths)->Destroy(0);
  return error;
}

int UintArray::BuildFixedLiteral() {
  int lengths[4];
  unsigned int low_index;
  int *low_slot;
  unsigned int high_index;
  int *high_slot;
  unsigned int end_index;
  int *end_slot;
  unsigned int tail_index;
  int *tail_slot;
  int error;

  UintArray_CreateSized((UintArray *)lengths, 288);
  low_index = 0;
  do {
    low_slot = (int *)(*lengths + low_index * 4);
    low_index++;
    *low_slot = 8;
  } while (low_index <= 143);
  high_index = 144;
  do {
    high_slot = (int *)(*lengths + high_index * 4);
    high_index++;
    *high_slot = 9;
  } while (high_index <= 255);
  end_index = 256;
  do {
    end_slot = (int *)(*lengths + end_index * 4);
    end_index++;
    *end_slot = 7;
  } while (end_index <= 279);
  tail_index = 280;
  do {
    tail_slot = (int *)(*lengths + tail_index * 4);
    tail_index++;
    *tail_slot = 8;
  } while (tail_index <= 287);
  error = BuildFromLengths((UintArray *)lengths, 15);
  ((UintArray *)lengths)->Destroy(0);
  return error;
}

// Works out code lengths, no longer than the limit, from how often each symbol appears.
void UintArray::BuildFromCounts(UintArray *counts, unsigned int max_length) {
  FloatArray weights;
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int previous_packages[3];
    int zero;
  } together;
  auto &previous_packages = together.previous_packages;
  auto &zero = together.zero;
#else
  int zero;
  int previous_packages[3];
#endif
  int packages[4];
  IndexArray single;
  IndexArray padding;
  unsigned int symbol_total;
  unsigned int scan;
  int used_count;
  unsigned int sum_index;
  int code_count;
  int reserved;
  unsigned int weight_index;
  int i;
  IndexArray *first_packages;
  int package_count;
  unsigned int j;
  int wanted;
  int spare_count;
  int spare_capacity;
  int spare_growth;
  int resized;
  int *null_data;
  unsigned int p;
  int *weight_data;
  IndexArray *package;
  unsigned int item;
  int *symbols;
  int *length_data;
  int *symbol_slot;
  int symbol;
  int *length_slot;
  int length;
  IndexArray *old_packages;
  int k;
  int pair;
  unsigned int partner;
  int n;
  IndexArray *repeat_packages;
  int sort_count;
  int *repeat_slot;
  IndexArray *first_package;
  IndexArray *new_packages;
  int last_count;
  IndexArray *second_package;
  unsigned int m;
  int *symbol_data;
  int *used_slot;
  int *weight_slot;
  int *count_slot;
  float total_weight;
  int *sum_slot;
  int *scan_slot;

  symbol_total = counts->count;
  AT(int, this, 52) = symbol_total;
  AT(int, this, 48) = max_length;
  scan = 0;
  used_count = 0;
  while (symbol_total > scan) {
    scan_slot = &counts->data[scan];
    scan++;
    if (*scan_slot == 0) {
      continue;
    }
    used_count++;
  }
  weights.unknown_10 = (int)(int **)((int)this + 32);
  if (used_count != 0) {
    sum_index = 0;
    total_weight = 0.0f;
    for (; symbol_total > sum_index; sum_index++) {
      sum_slot = &counts->data[sum_index];
      total_weight = (float)*(unsigned int *)sum_slot + total_weight;
    }
    code_count = AT(int, this, 52);
    weights.growth = 10;
    weights.data = NULL;
    weights.count = 0;
    weights.capacity = 0;
    zero = 0;
    reserved = FloatArray_Reserve(&weights, code_count, &zero);
    if (reserved == 0) {
      weights.count = 0;
      weights.capacity = 0;
    } else {
      weights.count = code_count;
    }
    weight_index = 0;
    while (*(unsigned int *)(int *)((int)this + 52) > weight_index) {
      weight_slot = &weights.data[weight_index];
      count_slot = &counts->data[weight_index];
      weight_index++;
      *(float *)weight_slot = (float)*(unsigned int *)count_slot / total_weight + *(float *)weight_slot;
    }
    IndexArrayList_Init((IndexArrayList *)previous_packages);
    IndexArrayList_Init((IndexArrayList *)packages);
    for (i = 0; AT(int, this, 52) > i; i++) {
      used_slot = &counts->data[i];
      if (*used_slot != 0) {
        IndexArray_Create(&single);
        single.Append(i);
        ((IndexArrayList *)packages)->Append(single.data, single.count, single.capacity, single.growth);
        single.Destroy(0);
      }
    }
    if (packages[1] != 0) {
      first_packages = (IndexArray *)*packages;
      package_count = packages[1];
      ((IndexArrayList *)this)->CombSort(first_packages, package_count);
    }
    for (j = 1; j <= max_length; j++) {
      ((IndexArrayList *)previous_packages)->Clear();
      if (((IndexArrayList *)previous_packages)->MakeRoom(packages[1]) != 0) {
        old_packages = (IndexArray *)*packages;
        previous_packages[1] = packages[1];
        for (k = 0; previous_packages[1] > k; k++) {
          ((IndexArray *)(*previous_packages + k * 16))->Assign(&old_packages[k]);
        }
      }
      ((IndexArrayList *)packages)->Clear();
      pair = 0;
      for (;;) {
        partner = pair + 1;
        if (*(unsigned int *)&previous_packages[1] <= partner) {
          break;
        }
        first_package = (IndexArray *)(*previous_packages + pair * 16);
        ((IndexArrayList *)packages)
            ->Append(first_package->data, first_package->count, first_package->capacity, first_package->growth);
        new_packages = (IndexArray *)*packages;
        last_count = packages[1];
        second_package = (IndexArray *)(*previous_packages + partner * 16);
        for (m = 0; *(unsigned int *)&second_package->count > m; m++) {
          symbol_data = &second_package->data[m];
          ((IndexArray *)((int)new_packages + last_count * 16 - 16))->Append(*symbol_data);
        }
        pair += 2;
      }
      if (j < max_length) {
        for (n = 0; AT(int, this, 52) > n; n++) {
          repeat_slot = &counts->data[n];
          if (*repeat_slot != 0) {
            IndexArray_Create(&single);
            single.Append(n);
            ((IndexArrayList *)packages)->Append(single.data, single.count, single.capacity, single.growth);
            single.Destroy(0);
          }
        }
        if (packages[1] != 0) {
          repeat_packages = (IndexArray *)*packages;
          sort_count = packages[1];
          ((IndexArrayList *)this)->CombSort(repeat_packages, sort_count);
        }
      }
    }
    wanted = used_count - 1;
    IndexArray_Create(&single);
    spare_count = single.count;
    spare_capacity = single.capacity;
    spare_growth = single.growth;
    padding.data = single.data;
    padding.count = spare_count;
    padding.capacity = spare_capacity;
    padding.growth = spare_growth;
    if (packages[2] < wanted) {
      resized = ((IndexArrayList *)packages)->Reserve(wanted, &padding);
    } else {
      resized = ((IndexArrayList *)packages)->Resize(wanted, &padding, spare_count);
    }
    if (resized == 1) {
      packages[1] = wanted;
    }
    padding.Destroy(0);
    if (resized == 1) {
      packages[1] = wanted;
    }
    null_data = NULL;
    single.Destroy(0);
    ((UintArray *)weights.unknown_10)->Clear();
    ((UintArray *)weights.unknown_10)->ResizeFilled(AT(int, this, 52), 0);
    for (p = 0; *(unsigned int *)&packages[1] > p; p++) {
      package = (IndexArray *)(*packages + p * 16);
      item = 0;
      while (*(unsigned int *)&package->count > item) {
        symbols = package->data;
        length_data = AT(int *, this, 32);
        symbol_slot = &symbols[item];
        symbol = *symbol_slot;
        item++;
        length_slot = &length_data[symbol];
        length = *length_slot;
        *length_slot = length + 1;
      }
    }
    AssignCodes();
    ((IndexArrayList *)packages)->Destroy(0);
    ((IndexArrayList *)previous_packages)->Destroy(0);
    if (weights.data == NULL) {
      return;
    }
    weight_data = weights.data;
    FREE(weight_data);
    weights.data = null_data;
  } else {
    ((UintArray *)weights.unknown_10)->ResizeFilled(symbol_total, 0);
    AssignCodes();
  }
}

int UintArray::BuildFromLengths(UintArray *lengths, int max_length) {
  UintArray *own_lengths;
  int *source;
  int i;
  int value;

  own_lengths = (UintArray *)(int **)((int)this + 32);
  own_lengths->Clear();
  if (own_lengths->MakeRoom(lengths->count) != 0) {
    AT(int, this, 36) = lengths->count;
    source = lengths->data;
    for (i = 0; AT(int, this, 36) > i; i++) {
      value = source[i];
      own_lengths->data[i] = value;
    }
  }
  AT(int, this, 52) = lengths->count;
  AT(int, this, 48) = max_length;
  return AssignCodes();
}

int UintArray::BuildLookup(DataBuffer *unused) {
  unsigned int i;
  int *slot;
  unsigned int symbol;
  int *length_slot;
  unsigned int j;
  int *code_slot;
  unsigned int code;
  unsigned int node;
  int *entry;
  int filled_nodes;

  SetSize(AT(int, this, 52) * 2);
  for (i = 0; i < (unsigned int)(AT(int, this, 52) * 2); i++) {
    slot = &data[i];
    *slot = 32767;
  }
  symbol = 0;
  node = 0;
  filled_nodes = 0;
  for (; *(unsigned int *)(int *)((int)this + 52) > symbol; symbol++) {
    for (j = 0; *(unsigned int *)(length_slot = &AT(int *, this, 32)[symbol]) > j; j++) {
      code_slot = &AT(int *, this, 16)[symbol];
      code = *code_slot;
      if ((unsigned int)(AT(int, this, 52) - 2) < node) {
        return 55;
      }
      entry = &data[((code >> (*length_slot - j - 1)) & 1) + node * 2];
      if (*entry - 32512 != 255) {
        node = *entry - AT(int, this, 52);
      } else if (*length_slot != j + 1) {
        node = filled_nodes + 1;
        *entry = AT(int, this, 52) + node;
        filled_nodes = node;
      } else {
        *entry = symbol;
        node = 0;
      }
    }
  }
  return 0;
}

void HuffmanTree_Destroy(Inflater *inflater, HuffmanNode *node) {
  if (node != NULL) {
    HuffmanTree_Destroy(inflater, node->zero_child);
    HuffmanTree_Destroy(inflater, node->one_child);
    operator delete((void *)(int)node);
  }
}

void UintArray::Destroy2(int free_memory) {
  int *result;

  ((UintArray *)(int **)((int)this + 32))->Destroy(0);
  ((UintArray *)(int **)((int)this + 16))->Destroy(0);
  Destroy(0);
  if (free_memory != 0) {
    operator delete((void *)(int)this);
    return;
  }
  return;
}

void Inflate_BuildCodes(Inflater *inflater, int *lengths, int *codes, unsigned int symbol_count, int *source_lengths) {
  unsigned int i;
  unsigned int scan_index;
  unsigned int longest_length;
  int table_bytes;
  int *length_counts;
  int *next_codes;
  unsigned int j;
  unsigned int count_index;
  int length;
  CountSlot *count_slot;
  int old_count;
  unsigned int bits;
  int previous_count;
  int code;
  unsigned int k;
  int symbol_length;
  int next_code;
  unsigned int candidate_length;

  for (i = 0; i < symbol_count; i++) {
    lengths[i] = source_lengths[i];
    codes[i] = 0;
  }
  scan_index = 0;
  longest_length = 0;
  while (scan_index < symbol_count) {
    candidate_length = source_lengths[scan_index];
    scan_index++;
    if (candidate_length <= longest_length) {
      continue;
    }
    longest_length = candidate_length;
  }
  table_bytes = longest_length * 4;
  length_counts = (int *)operator new[](table_bytes + 4);
  next_codes = (int *)operator new[](table_bytes + 4);
  for (j = 0; j < longest_length + 1; j++) {
    length_counts[j] = 0;
    next_codes[j] = 0;
  }
  count_index = 0;
  while (count_index < symbol_count) {
    length = source_lengths[count_index];
    count_index++;
    count_slot = (CountSlot *)&length_counts[length];
    old_count = count_slot->old_count;
    count_slot->old_count = old_count + 1;
  }
  *length_counts = 0;
  bits = 1;
  code = 0;
  for (; bits <= longest_length; bits++) {
    previous_count = *(int *)((int)&length_counts[bits] - 4);
    code = (previous_count + code) * 2;
    next_codes[bits] = code;
  }
  for (k = 0; k < symbol_count; k++) {
    symbol_length = source_lengths[k];
    if (symbol_length != 0) {
      next_code = next_codes[symbol_length];
      next_codes[symbol_length] = next_code + 1;
      codes[k] = next_code;
    }
  }
  if (length_counts != NULL) {
    operator delete[]((void *)(int)length_counts);
  }
  if (next_codes != NULL) {
    operator delete[]((void *)(int)next_codes);
    return;
  }
  return;
}

void Inflate_BuildFixedCodes(Inflater *inflater, int *lengths, int *codes) {
  unsigned int short_symbol;
  unsigned int long_symbol;
  unsigned int end_symbol;
  unsigned int last_symbol;

  short_symbol = 0;
  do {
    lengths[short_symbol] = 8;
    codes[short_symbol] = short_symbol + 48;
    short_symbol++;
  } while (short_symbol <= 143);
  long_symbol = 144;
  do {
    lengths[long_symbol] = 9;
    codes[long_symbol] = long_symbol + 256;
    long_symbol++;
  } while (long_symbol <= 255);
  end_symbol = 256;
  do {
    lengths[end_symbol] = 7;
    codes[end_symbol] = end_symbol - 256;
    end_symbol++;
  } while (end_symbol <= 279);
  last_symbol = 280;
  do {
    lengths[last_symbol] = 8;
    codes[last_symbol] = last_symbol - 88;
    last_symbol++;
  } while (last_symbol <= 287);
}

// Unpacks compressed data.
int Inflate_Decompress(Inflater *inflater, unsigned int data_length, Compressed *data) {
#ifdef PC
  // The game relies on these being side by side.
  struct {
    int block[4];
    int bit_mask;
    int position;
  } together;
  auto &block = together.block;
  auto &bit_mask = together.bit_mask;
  auto &position = together.position;
#else
  int position;
  int bit_mask;
  int block[4];
#endif
  int distance;
  int code_length_count;
  int *literal_lengths;
  int *literal_codes;
  int *distance_lengths;
  int *distance_codes;
  int fixed_lengths[281];
  int length_buffer[41];
  int fixed_codes[247];
  int code_buffer[75];
  unsigned char method_byte;
  unsigned char flag_byte;
  int window_size;
  unsigned char *window;
  int window_mask;
  int aligned_position;
  int block_type;
  HuffmanNode *literal_tree;
  HuffmanNode *distance_tree;
  HuffmanNode *node;
  HuffmanNode *one_child;
  unsigned int symbol;
  int window_position;
  Node *distance_node;
  Node *distance_child;
  int distance_code;
  int code_bit_4;
  int code_bit_3;
  int code_bit_2;
  int code_bit_1;
  unsigned int copied_count;
  unsigned char copied_byte;

  bit_mask = 1;
  position = 1;
  method_byte = data->method_byte;
  position = 2;
  flag_byte = data->flag_byte;
  literal_tree = NULL;
  if ((method_byte & 15) == 8) {
    window_size = 1 << ((unsigned int)method_byte >> 4) + 8;
    window = (unsigned char *)operator new[](window_size);
    if ((unsigned int)(flag_byte * 0x4000000) >> 31 == 0) {
      block[3] = 0;
      window_mask = window_size - 1;
      window_position = 0;
      do {
        block[2] = Inflate_ReadBit(inflater, data, &position, &bit_mask);
        block[1] = Inflate_ReadBits(inflater, data, &position, &bit_mask, 2);
        if ((unsigned int)position < data_length) {
          if (block[1] == 0) {
            if (bit_mask != 0) {
              bit_mask = 0;
              aligned_position = position;
              position = aligned_position + 1;
            }
            if ((unsigned int)position < data_length) {
              position =
                  position +
                  (*(unsigned char *)((int)data + position + 1) + *(unsigned char *)((int)data + position) * 256) + 4;
              continue;
            }
          } else if (block[1] != 1) {
            block_type = block[1];
            if (block_type == 2) {
              Inflate_ReadDynamicTrees(inflater, (Block *)block, &distance, &code_length_count, &literal_lengths,
                                       &literal_codes, (int *)&distance_lengths, (int *)&distance_codes, length_buffer,
                                       code_buffer, data, &position, &bit_mask);
              literal_tree = HuffmanTree_Build(inflater, *block + 257, literal_lengths, literal_codes);
              distance_tree = HuffmanTree_Build(inflater, distance + 1, distance_lengths, distance_codes);
            decode_symbols:;
              block[3] = (int)distance_tree;
              node = literal_tree;
              if (literal_tree != NULL) {
                do {
                  if (Inflate_ReadBit(inflater, data, &position, &bit_mask) != 0) {
                    node = node->one_child;
                  } else {
                    node = node->zero_child;
                  }
                  if (node == NULL) {
                    break;
                  }
                  if (node->zero_child != NULL) {
                    continue;
                  }
                  one_child = node->one_child;
                  if (one_child != NULL) {
                    continue;
                  }
                  symbol = node->symbol;
                  if (symbol < 256) {
                    window[window_position] = (signed char)symbol;
                    window_position = (window_position + 1) & window_mask;
                    if (VCALL(inflater->unknown_0, 24)(inflater->unknown_0, symbol & 255) != 1) {
                      break;
                    }
                    node = literal_tree;
                    continue;
                  }
                  if (symbol != 256) {
                    if (symbol <= 285) {
                      *block = Inflate_ReadLength(inflater, symbol, data, &position, &bit_mask);
                      if (block[1] != 1) {
                        distance_node = (Node *)block[3];
                        for (;;) {
                          if (distance_node->zero_child != 0) {
                          walk_distance_tree:;
                            if (Inflate_ReadBit(inflater, data, &position, &bit_mask) != 0) {
                              distance_node = distance_node->one_child;
                            } else {
                              distance_node = (Node *)distance_node->zero_child;
                            }
                            continue;
                          }
                          distance_child = distance_node->one_child;
                          if (distance_child == NULL) {
                            break;
                          }
                          goto walk_distance_tree;
                        }
                        distance_code = distance_node->symbol;
                      } else {
                        code_bit_4 = Inflate_ReadBit(inflater, data, &position, &bit_mask);
                        code_bit_3 = Inflate_ReadBit(inflater, data, &position, &bit_mask);
                        code_bit_2 = Inflate_ReadBit(inflater, data, &position, &bit_mask);
                        code_bit_1 = Inflate_ReadBit(inflater, data, &position, &bit_mask);
                        distance_code = Inflate_ReadBit(inflater, data, &position, &bit_mask) +
                                        (code_bit_4 * 16 + code_bit_3 * 8 + code_bit_2 * 4 + code_bit_1 * 2);
                      }
                      copied_count = 0;
                      distance = Inflate_ReadDistance(inflater, distance_code, data, &position, &bit_mask);
                      while (copied_count < *(unsigned int *)block) {
                        copied_byte = *(signed char *)&window[(window_position - distance) & window_mask];
                        if (VCALL(inflater->unknown_0, 24)(inflater->unknown_0, copied_byte) == 1) {
                          window[window_position] = copied_byte;
                          window_position = (window_position + 1) & window_mask;
                          copied_count++;
                          continue;
                        }
                        goto failed;
                      }
                      node = literal_tree;
                      continue;
                    }
                    node = literal_tree;
                    continue;
                  }
                  goto end_of_block;
                } while (data_length > (unsigned int)position);
              } else {
              end_of_block:;
                HuffmanTree_Destroy(inflater, literal_tree);
                HuffmanTree_Destroy(inflater, (HuffmanNode *)(Node *)block[3]);
                block[3] = 0;
                literal_tree = NULL;
                continue;
              }
            }
          } else {
            Inflate_BuildFixedCodes(inflater, fixed_lengths, fixed_codes);
            literal_tree = HuffmanTree_Build(inflater, 288, fixed_lengths, fixed_codes);
            distance_tree = NULL;
            goto decode_symbols;
          }
        }
        goto failed;
      } while (block[2] == 0);
      operator delete[]((void *)(int)window);
      return 1;
    }
  failed:;
    if (window != NULL) {
      operator delete[]((void *)(int)window);
    }
  }
  if (literal_tree != NULL) {
    HuffmanTree_Destroy(inflater, literal_tree);
  }
  if (block[3] != 0) {
    HuffmanTree_Destroy(inflater, (HuffmanNode *)(Node *)block[3]);
  }
  return 0;
}

int Inflate_ReadBits(Inflater *inflater, Compressed *data, int *position, int *bit_mask, unsigned int bit_count) {
  unsigned int bit_index;
  int value;
  int place_value;

  bit_index = 0;
  value = 0;
  place_value = 1;
  for (; bit_index < bit_count; bit_index++) {
    if (Inflate_ReadBit(inflater, data, position, bit_mask) != 0) {
      value |= place_value;
    }
    place_value *= 2;
  }
  return value;
}

int Inflate_ReadDistance(Inflater *inflater, unsigned int code, Compressed *data, int *position, int *bit_mask) {
  int extra_bits;
  int two;
  int base_distance;

  if (code <= 3) {
    return code + 1;
  }
  extra_bits = (code - 4) >> 1;
  two = 2;
  base_distance = (4 << extra_bits) + 1;
  return base_distance + (code & 1) * (two << extra_bits) +
         Inflate_ReadBits(inflater, data, position, bit_mask, (code - 2) >> 1);
}

int Inflate_ReadDynamicTrees(Inflater *inflater, Block *block, int *distance_count, int *code_length_count,
                             int **literal_lengths, int **literal_codes, int *distance_lengths, int *distance_codes,
                             int *length_buffer, int *code_buffer, Compressed *data, int *position, int *bit_mask) {
  int code_length_order[19];
  int order_lengths[19];
  int order_code_lengths[19];
  int order_codes[19];
  unsigned int clear_index;
  unsigned int i;
  HuffmanNode *order_tree;
  unsigned int written;
  HuffmanNode *node;
  HuffmanNode *one_child;
  unsigned int symbol;
  int repeat_count;
  int previous_length;
  int zero_count;
  int long_zero_count;

  block->literal_count = 0;
  *distance_count = 0;
  *code_length_count = 0;
  block->literal_count = Inflate_ReadBits(inflater, data, position, bit_mask, 5);
  *distance_count = Inflate_ReadBits(inflater, data, position, bit_mask, 5);
  *code_length_count = Inflate_ReadBits(inflater, data, position, bit_mask, 4);
  memcpy(code_length_order, (void *)table_48, 76);
  clear_index = 0;
  do {
    order_lengths[clear_index] = 0;
    clear_index++;
  } while (clear_index < 19);
  for (i = 0; (unsigned int)(*code_length_count + 4) > i; i++) {
    order_lengths[code_length_order[i]] = Inflate_ReadBits(inflater, data, position, bit_mask, 3);
  }
  Inflate_BuildCodes(inflater, order_code_lengths, order_codes, 19, order_lengths);
  *literal_lengths = length_buffer;
  *literal_codes = code_buffer;
  *distance_lengths = (int)&length_buffer[block->literal_count + 257];
  *distance_codes = (int)&code_buffer[block->literal_count + 257];
  order_tree = HuffmanTree_Build(inflater, 19, order_code_lengths, order_codes);
  written = 0;
  node = order_tree;
  while ((unsigned int)(block->literal_count + *distance_count + 258) > written) {
    if (Inflate_ReadBit(inflater, data, position, bit_mask) != 0) {
      node = node->one_child;
    } else {
      node = node->zero_child;
    }
    if (node->zero_child != NULL) {
      continue;
    }
    one_child = node->one_child;
    if (one_child != NULL) {
      continue;
    }
    symbol = node->symbol;
    if (symbol <= 15) {
      length_buffer[written] = symbol;
      written++;
    } else if (symbol == 16) {
      repeat_count = Inflate_ReadBits(inflater, data, position, bit_mask, 2) + 3;
      while (repeat_count != 0) {
        previous_length = *(int *)((int)&length_buffer[written] - 4);
        repeat_count--;
        length_buffer[written] = previous_length;
        written++;
      }
    } else if (symbol == 17) {
      for (zero_count = Inflate_ReadBits(inflater, data, position, bit_mask, 3) + 3; zero_count != 0; zero_count--) {
        length_buffer[written] = 0;
        written++;
      }
    } else if (symbol == 18) {
      for (long_zero_count = Inflate_ReadBits(inflater, data, position, bit_mask, 7) + 11; long_zero_count != 0;
           long_zero_count--) {
        length_buffer[written] = 0;
        written++;
      }
    }
    node = order_tree;
  }
  Inflate_BuildCodes(inflater, *literal_lengths, *literal_codes, block->literal_count + 257, *literal_lengths);
  Inflate_BuildCodes(inflater, (int *)*distance_lengths, (int *)*distance_codes, *distance_count + 1,
                     (int *)*distance_lengths);
  HuffmanTree_Destroy(inflater, order_tree);
  return 1;
}

int Inflate_ReadLength(Inflater *inflater, unsigned int code, Compressed *data, int *position, int *bit_mask) {
  int extra_bits;
  int two;
  int base_length;

  if (code <= 264) {
    return code - 254;
  }
  if (code >= 285) {
    return 258;
  }
  extra_bits = (code - 265) >> 2;
  two = 2;
  base_length = (8 << extra_bits) + 3;
  return base_length + ((code - 265) & 3) * (two << extra_bits) +
         Inflate_ReadBits(inflater, data, position, bit_mask, ((code - 265) >> 2) + 1);
}

void Inflator_CopyStoredBlock(Inflator *inflator, DataBuffer *out, Data *data, int *bit_position,
                              OutPosition *out_position, unsigned int data_size) {
  unsigned int byte_position;
  unsigned int length;
  int read_position;
  unsigned int needed;
  unsigned int copied;
  DataBuffer *write_position;
  DataBuffer *target;

  while ((*bit_position & 7) != 0) {
    (*bit_position)++;
  }
  byte_position = *(unsigned int *)bit_position >> 3;
  if (byte_position >= data_size - 4) {
    inflator->error = 52;
  } else {
    length = *(unsigned char *)((int)data + byte_position + 1) * 256 + *(unsigned char *)((int)data + byte_position);
    read_position = byte_position + 4;
    if (length +
            (*(unsigned char *)((int)data + (byte_position + 2)) +
             *(unsigned char *)((int)data + byte_position + 3) * 256) -
            65280 !=
        255) {
      inflator->error = 21;
    } else {
      needed = (int)out_position->out + length;
      if (*(unsigned int *)&out->size <= needed) {
        ((ByteArray *)out)->SetSize(needed);
      }
      if (read_position + length <= data_size) {
        copied = 0;
        while (copied < length) {
          write_position = out_position->out;
          copied++;
          out_position->out = (DataBuffer *)&write_position->gray;
          target = (DataBuffer *)(*(int *)out + (int)write_position);
          target->byte = *(signed char *)((int)data + read_position);
          read_position++;
        }
        *bit_position = read_position * 8;
      } else {
        inflator->error = 23;
      }
    }
  }
}

int Inflator_DecodeSymbol(Inflator *inflator, DataBuffer *data, unsigned int *bit_position, int *tree,
                          unsigned int data_size) {
  int bit;
  unsigned int node;
  int *entry_slot;
  unsigned int entry;
  unsigned int code_count;
  int is_leaf;
  int error;

  node = 0;
  is_leaf = 0;
  do {
    if ((*(int *)bit_position & 7) == 0 && data_size < *bit_position >> 3) {
      inflator->error = 10;
      return 0;
    }
    bit = BitStream_ReadBit(bit_position, data);
    if (node >= *(unsigned int *)&tree[13]) {
      error = 11;
    } else {
      entry_slot = (int *)(*tree + (bit + node * 2) * 4);
      entry = *entry_slot;
      code_count = tree[13];
      if (entry < code_count) {
        is_leaf = 1;
      } else {
        is_leaf = 0;
      }
      if (is_leaf != 0) {
        node = 0;
      } else {
        node = entry - code_count;
      }
      error = 0;
    }
    inflator->error = error;
    if (error == 0) {
      continue;
    }
    return 0;
  } while (is_leaf == 0);
  return entry;
}

int Inflator_HasError(Inflator *inflator) {
  if (inflator->error != 0) {
    return 1;
  }
  return inflator->error;
}

void Inflator_Inflate(Inflator *inflator, DataBuffer *out, ByteArray *data, int data_start) {
  int bit_position;
  DataBuffer *out_position;
  int is_final;
  int type_low;
  int block_type;

  inflator->error = 0;
  bit_position = 0;
  out_position = NULL;
  do {
    if (*(unsigned int *)&data->count <= (unsigned int)bit_position >> 3) {
      inflator->error = 52;
      return;
    }
    is_final = BitStream_ReadBit((unsigned int *)&bit_position, (DataBuffer *)((int)data->data + data_start));
    type_low = BitStream_ReadBit((unsigned int *)&bit_position, (DataBuffer *)((int)data->data + data_start));
    block_type =
        type_low + BitStream_ReadBit((unsigned int *)&bit_position, (DataBuffer *)((int)data->data + data_start)) * 2;
    if (block_type == 3) {
      inflator->error = 20;
      return;
    }
    if (block_type == 0) {
      Inflator_CopyStoredBlock(inflator, out, (Data *)((int)data->data + data_start), &bit_position,
                               (OutPosition *)&out_position, data->count);
    } else {
      Inflator_InflateBlock(inflator, out, (DataBuffer *)((int)data->data + data_start), (unsigned int *)&bit_position,
                            (int *)&out_position, data->count, block_type);
    }
    if (Inflator_HasError(inflator) == 0) {
      continue;
    }
    return;
  } while (is_final == 0);
  ((ByteArray *)out)->SetSize((int)out_position);
}

// Unpacks one compressed block, copying literals and earlier stretches of output.
int Inflator_InflateBlock(Inflator *inflator, DataBuffer *out, DataBuffer *data, unsigned int *bit_position,
                          int *out_position, unsigned int data_size, int block_type) {
  int failed;
  unsigned int symbol;
  int decode_error;
  DataBuffer *target;
  int length_base;
  int length_extra_bits;
  unsigned int length;
  unsigned int distance_code;
  int distance_error;
  int distance_base;
  int distance_extra_bits;
  unsigned int start;
  int backward;
  unsigned int end;
  unsigned int copied;
  unsigned int source_position;
  DataBuffer *source;
  DataBuffer *destination;
  int error;

  if (block_type == 1) {
    ((UintArray *)inflator->literal_tree)->BuildFixedLiteral();
    ((UintArray *)inflator->distance_tree)->BuildFixedDistance();
  } else if (block_type == 2) {
    Inflator_ReadDynamicTrees(inflator, (UintArray *)inflator->literal_tree, (UintArray *)inflator->distance_tree, data,
                              bit_position, data_size);
  }
  failed = Inflator_HasError(inflator);
  if (failed != 0) {
    return failed;
  }
  do {
    symbol = Inflator_DecodeSymbol(inflator, data, bit_position, (int *)(UintArray *)inflator->literal_tree, data_size);
    decode_error = Inflator_HasError(inflator);
    if (decode_error != 0) {
      return decode_error;
    }
    if (symbol == 256) {
      return decode_error;
    }
    if (symbol <= 255) {
      if (*(unsigned int *)&out->size <= *(unsigned int *)out_position) {
        ((ByteArray *)out)->SetSize(*out_position * 2 + 2);
      }
      target = (DataBuffer *)(*(int *)out + *out_position);
      *(unsigned char *)target = (signed char)symbol;
      (*out_position)++;
      continue;
    }
    if (symbol - 257 > 28) {
      continue;
    }
    length_base = *(int *)((int)length_base_by_symbol + symbol * 4);
    length_extra_bits = *(int *)((int)length_extra_bits_by_symbol + symbol * 4);
    if (data_size <= *bit_position >> 3) {
    out_of_bits:;
      error = 51;
      inflator->error = error;
      return error;
    }
    length = (int)BitStream_ReadBits(bit_position, data, length_extra_bits) + length_base;
    distance_code =
        Inflator_DecodeSymbol(inflator, data, bit_position, (int *)(UintArray *)inflator->distance_tree, data_size);
    distance_error = Inflator_HasError(inflator);
    if (distance_error != 0) {
      return distance_error;
    }
    if (distance_code > 29) {
      error = 18;
      inflator->error = error;
      return error;
    }
    distance_base = *(int *)((int)distance_base_table + distance_code * 4);
    distance_extra_bits = *(int *)((int)distance_extra_bits_table + distance_code * 4);
    if (data_size > *bit_position >> 3) {
      start = *out_position;
      backward = start - ((int)BitStream_ReadBits(bit_position, data, distance_extra_bits) + distance_base);
      end = start + length;
      if (*(unsigned int *)&out->size <= end) {
        ((ByteArray *)out)->SetSize(end * 2);
      }
      copied = 0;
      source_position = backward;
      while (copied < length) {
        copied++;
        source = (DataBuffer *)(*(int *)out + source_position);
        source_position++;
        destination = (DataBuffer *)(*(int *)out + *out_position);
        destination->byte = source->byte;
        (*out_position)++;
        if (source_position < start) {
          continue;
        }
        source_position = backward;
      }
      continue;
    }
    goto out_of_bits;
  } while (1);
  return 0;
}

// Reads the Huffman tables stored at the start of a compressed block.
void Inflator_ReadDynamicTrees(Inflator *inflator, UintArray *literal_tree, UintArray *distance_tree, DataBuffer *data,
                               unsigned int *bit_position, unsigned int data_size) {
  int literal_lengths[5];
  int distance_lengths[4];
  int code_lengths[5];
  unsigned int literal_total;
  DataBuffer *code_count;
  unsigned int order_index;
  int ordered_symbol;
  int *unused_slot;
  int *ordered_slot;
  unsigned int total;
  unsigned int filled;
  unsigned int code;
  int *length_slot;
  int *distance_data;
  int repeat_extra;
  unsigned int previous_index;
  int *previous_data;
  int *previous_slot;
  int previous_length;
  unsigned int i;
  int *repeat_slot;
  int *repeat_data;
  int zero_extra;
  unsigned int j;
  int *zero_slot;
  int *zero_data;
  int long_extra;
  unsigned int k;
  int error;
  int *long_slot;
  int *long_data;

  UintArray_CreateFilled((UintArray *)literal_lengths, 288, 0);
  UintArray_CreateFilled((UintArray *)distance_lengths, 32, 0);
  if (data_size - 2 <= *bit_position >> 3) {
    inflator->error = 49;
  } else {
    literal_total = (unsigned int)&BitStream_ReadBits(bit_position, data, 5)[1].gray;
    code_lengths[4] = (int)&BitStream_ReadBits(bit_position, data, 5)->gray;
    code_count = BitStream_ReadBits(bit_position, data, 4);
    UintArray_CreateSized((UintArray *)code_lengths, 19);
    order_index = 0;
    do {
      if (order_index >= (unsigned int)&code_count->size) {
        ordered_symbol = *(int *)((int)code_length_order + order_index * 4);
        unused_slot = (int *)(*code_lengths + ordered_symbol * 4);
        *unused_slot = 0;
      } else {
        ordered_slot = (int *)(*code_lengths + *(int *)((int)code_length_order + order_index * 4) * 4);
        *ordered_slot = (int)BitStream_ReadBits(bit_position, data, 3);
      }
      order_index++;
    } while (order_index < 19);
    literal_lengths[4] = (int)(UintArray *)inflator->code_length_tree;
    inflator->error = ((UintArray *)inflator->code_length_tree)->BuildFromLengths((UintArray *)code_lengths, 7);
    if (Inflator_HasError(inflator) == 0) {
      total = literal_total + code_lengths[4];
      filled = 0;
      while (total > filled) {
        code = Inflator_DecodeSymbol(inflator, data, bit_position, (int *)literal_lengths[4], data_size);
        if (Inflator_HasError(inflator) == 0) {
          if (code <= 15) {
            if (filled < literal_total) {
              length_slot = (int *)(*literal_lengths + filled * 4);
            } else {
              distance_data = (int *)*distance_lengths;
              length_slot = &distance_data[filled - literal_total];
            }
            *length_slot = code;
            filled++;
            continue;
          }
          if (code == 16) {
            if (data_size > *bit_position >> 3) {
              repeat_extra = (int)BitStream_ReadBits(bit_position, data, 2);
              previous_index = filled - 1;
              if (previous_index >= literal_total) {
                previous_data = (int *)*distance_lengths;
                previous_index = filled - literal_total - 1;
              } else {
                previous_data = (int *)*literal_lengths;
              }
              previous_slot = &previous_data[previous_index];
              previous_length = *previous_slot;
              for (i = 0; i < (unsigned int)(repeat_extra + 3); i++) {
                if (total <= filled) {
                  error = 13;
                  inflator->error = error;
                  goto done;
                }
                if (filled < literal_total) {
                  repeat_slot = (int *)(*literal_lengths + filled * 4);
                } else {
                  repeat_data = (int *)*distance_lengths;
                  repeat_slot = &repeat_data[filled - literal_total];
                }
                *repeat_slot = previous_length;
                filled++;
              }
              continue;
            }
          out_of_bits:;
            error = 50;
            inflator->error = error;
          } else {
            if (code == 17) {
              if (data_size > *bit_position >> 3) {
                zero_extra = (int)BitStream_ReadBits(bit_position, data, 3);
                for (j = 0; j < (unsigned int)(zero_extra + 3); j++) {
                  if (total <= filled) {
                    error = 14;
                    inflator->error = error;
                    goto done;
                  }
                  if (filled < literal_total) {
                    zero_slot = (int *)(*literal_lengths + filled * 4);
                  } else {
                    zero_data = (int *)*distance_lengths;
                    zero_slot = &zero_data[filled - literal_total];
                  }
                  *zero_slot = 0;
                  filled++;
                }
                continue;
              }
              goto out_of_bits;
            }
            if (code != 18) {
              error = 16;
              inflator->error = error;
            } else {
              if (data_size <= *bit_position >> 3) {
                goto out_of_bits;
              }
              long_extra = (int)BitStream_ReadBits(bit_position, data, 7);
              for (k = 0; k < (unsigned int)(long_extra + 11); k++) {
                if (total <= filled) {
                  error = 15;
                  inflator->error = error;
                  goto done;
                }
                if (filled < literal_total) {
                  long_slot = (int *)(*literal_lengths + filled * 4);
                } else {
                  long_data = (int *)*distance_lengths;
                  long_slot = &long_data[filled - literal_total];
                }
                *long_slot = 0;
                filled++;
              }
              continue;
            }
          }
        }
        goto done;
      }
      if (AT(int, *literal_lengths, 1024) == 0) {
        error = 64;
        inflator->error = error;
      } else {
        inflator->error = literal_tree->BuildFromLengths((UintArray *)literal_lengths, 15);
        if (Inflator_HasError(inflator) == 0) {
          inflator->error = distance_tree->BuildFromLengths((UintArray *)distance_lengths, 15);
          Inflator_HasError(inflator);
        }
      }
    }
  done:;
    ((UintArray *)code_lengths)->Destroy(0);
  }
  ((UintArray *)distance_lengths)->Destroy(0);
  ((UintArray *)literal_lengths)->Destroy(0);
}

void ByteArray::Compress(DataBuffer *data, Vec3 *settings) {
  DeflateSettings deflate_settings;
  int compressed[4];
  int block_type;
  int use_matching;
  int size;
  int bytes;
  int checksum;
  unsigned int i;

  Append(120);
  Append(1);
  CONSTRUCT((ByteArray *)compressed, ByteArray, ());
  block_type = settings->x;
  use_matching = settings->y;
  deflate_settings.window_size = settings->z;
  deflate_settings.use_matching = use_matching;
  if (block_type == 0) {
    Deflate_Store(&deflate_settings, (ByteArray *)compressed, data, &deflate_settings);
  } else if (block_type == 1) {
    Deflate_CompressFixed(&deflate_settings, (ByteArray *)compressed, data, &deflate_settings);
  } else if (block_type == 2) {
    Deflate_CompressDynamic(&deflate_settings, (ByteArray *)compressed, data, &deflate_settings);
  }
  size = data->size;
  if (((ByteArray *)data)->IsEmpty() == 0) {
    bytes = *(int *)data;
  } else {
    bytes = 0;
  }
  checksum = Adler32_Compute((int)adler_checksum_object, (DataBuffer *)bytes, size);
  for (i = 0; *(unsigned int *)&compressed[1] > i; i++) {
    Append(*(unsigned char *)(*compressed + i));
  }
  AppendInt32(checksum);
  ((ByteArray *)compressed)->ByteArray::~ByteArray();
}

int Zlib_Decompress(DataBuffer *out, ByteArray *data, int *ignore_checksum) {
  int code_lengths[6];
  int code_codes[4];
  int code_first[4];
  int distance_lengths[6];
  int distance_codes[4];
  int distance_first[4];
  int literal_lengths[6];
  int literal_codes[4];
  int literal_first[4];
  int inflator;
  DataBuffer *header;
  int error;
  int stored_checksum;
  int out_size;
  int out_bytes;

  UintArray_Create((UintArray *)literal_first);
  UintArray_Create((UintArray *)literal_codes);
  UintArray_Create((UintArray *)literal_lengths);
  UintArray_Create((UintArray *)distance_first);
  UintArray_Create((UintArray *)distance_codes);
  UintArray_Create((UintArray *)distance_lengths);
  UintArray_Create((UintArray *)code_first);
  UintArray_Create((UintArray *)code_codes);
  UintArray_Create((UintArray *)code_lengths);
  if (data->count < 2) {
    error = 53;
  } else {
    header = data->data;
    if ((unsigned int)(header->gray + *(unsigned char *)header * 256) % 31 != 0) {
      error = 24;
    } else if ((*(unsigned char *)header & 15) != 8 || (unsigned int)*(unsigned char *)header >> 4 > 7) {
      error = 25;
    } else if ((unsigned int)(header->gray * 0x4000000) >> 31 != 0) {
      error = 26;
    } else {
      Inflator_Inflate((Inflator *)&inflator, out, data, 2);
      error = inflator;
      if (error == 0) {
        if (*ignore_checksum == 0) {
          stored_checksum = ((PngImage *)((int)data->data + (data->count - 4)))->ReadStoredChecksum(data->data);
          out_size = out->size;
          if (((ByteArray *)out)->IsEmpty() == 0) {
            out_bytes = *(int *)out;
          } else {
            out_bytes = 0;
          }
          if (Adler32_Compute((int)adler_checksum_object, (DataBuffer *)out_bytes, out_size) != stored_checksum) {
            error = 58;
          } else {
            error = 0;
          }
        } else {
          error = 0;
        }
      }
    }
  }
  HuffmanTreeSet_Destroy((int)&inflator, 0);
  return error;
}

int PngImage::ReadStoredChecksum(DataBuffer *unused) {
  return (AT(unsigned char, this, 0) << 24) | (AT(unsigned char, this, 1) << 16) | (AT(unsigned char, this, 2) << 8) |
         AT(unsigned char, this, 3);
}

HuffmanNode::HuffmanNode() {
  zero_child = NULL;
  one_child = NULL;
  symbol = 0x7fffffff;
}

void HuffmanTreeSet_Destroy(int trees, int free_memory) {
  int *result;

  ((UintArray *)(trees + 116))->Destroy2(0);
  ((UintArray *)(trees + 60))->Destroy2(0);
  ((UintArray *)(trees + 4))->Destroy2(0);
  if (free_memory != 0) {
    operator delete((void *)trees);
    return;
  }
  return;
}
