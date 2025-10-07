#include <iostream>
#include <fstream>
#include <vector>
#ifdef __aarch64__
#include "sse2neon.h"
#else
#include <emmintrin.h> 
#include <smmintrin.h> 
#endif 

int sort_by_index_parity_sse(const int* input, int* output, int size) {
    if (!input || !output || size <= 0) return 1; 
    int even_count = (size + 1) / 2;
    int odd_count = size / 2;
    int even_idx = 0, odd_idx = even_count;
    int i = 0;
    
    for (; i + 4 <= size; i += 4) {
        __m128i vals = _mm_loadu_si128((__m128i*)&input[i]);
        output[even_idx++] = _mm_extract_epi32(vals, 0);
        output[even_idx++] = _mm_extract_epi32(vals, 2);
        output[odd_idx++] = _mm_extract_epi32(vals, 1);
        output[odd_idx++] = _mm_extract_epi32(vals, 3);
    }
    for (; i < size; ++i) {
        if (i % 2 == 0) output[even_idx++] = input[i];
        else output[odd_idx++] = input[i];
    }
    return 0;
}

bool read_array_from_file(const char* filename, std::vector<int>& arr, int& size) {
    std::ifstream fin(filename);
    if (!fin) return false;
    fin >> size;
    if (size <= 0) return false;
    arr.resize(size);
    for (int i = 0; i < size; i++) {
        fin >> arr[i];
    }
    return true;
}

int main() {
    std::vector<int> input;
    int size;
    if (!read_array_from_file("input.txt", input, size)) {
        std::cerr << "Ошибка чтения файла" << std::endl;
        return 1;
    }
    if (size == 0) {
        std::cerr << "Пустой массив" << std::endl;
        return 1;
    }
    std::vector<int> output(size);
    int status = sort_by_index_parity_sse(input.data(), output.data(), size);
    if (status != 0) {
        std::cerr << "Ошибка сортировки" << std::endl;
        return status;
    }
    std::ofstream fout("output.txt");
    for (int v : output) fout << v << " ";
    fout << std::endl;
    std::cout << "Сортировка завершена успешно" << std::endl;
    return 0;
}