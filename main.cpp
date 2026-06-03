#include <iostream>
#include <fstream>
#include <string>
#include <omp.h>
#include <cmath>
#include <stdint.h>
#include <sstream>


void naive_matmul(float *C, float *A, float *B, uint32_t m, uint32_t n, uint32_t p) {
    //TODO : Implement naive matrix multiplication
    // A is m x n, B is n x p, C is m x p
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < p; j++) {
            float sum = 0;
            for (int k = 0; k < n; k++) {
                sum += A[i * n + k] * B[k * p + j];
            }
            C[i * p + j] = sum;
        }
    }
}

void blocked_matmul(float *C, float *A, float *B, uint32_t m, uint32_t n, uint32_t p, uint32_t block_size) {
    // TODO: Implement blocked matrix multiplication
    // A is m x n, B is n x p, C is m x p
    // Use block_size to divide matrices into submatrices
    for (int ii = 0; ii < m; ii += block_size){
        for (int jj = 0; jj < p; jj += block_size){
            for (int kk = 0; kk < n; kk += block_size){
                 for (int i = ii; i < std::min(ii + block_size, m); i++){
                    for (int j = jj; j < std::min(jj + block_size, p); j++) {
                        for (int k = kk; k < std::min(kk + block_size, n); k++)
                            C[i * p + j] += A[i * n + k] * B[k * p + j];
                    }
                }
            }
        }
    }
}

void parallel_matmul(float *C, float *A, float *B, uint32_t m, uint32_t n, uint32_t p) {
    // TODO: Implement parallel matrix multiplication using OpenMP
    // A is m x n, B is n x p, C is m x p
    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < p; j++) {
            for (int k = 0; k < n; k++) {
                C[i * p + j] += A[i * n + k] * B[k * p + j];
            }
        }
    }
}
float* read_file(const std::string &file, int *row, int *col){
    std::ifstream file_reader(file);
    std::string meta_data = "";
    getline(file_reader, meta_data);
    std::stringstream row_col(meta_data);
    
    row_col >> *row;
    row_col >> *col;

    float *array = new float[*row * *col];

    int index = 0;
    std::string cur_line;
    while (getline (file_reader, cur_line)) {
        std::stringstream values(cur_line);
        float value;
        while (values >> value){
            array[index++] = value;
        }
    }
    file_reader.close();
    return array;
}
float round_up(float value, int decimal_places) {
    const int multiplier = std::pow(10, decimal_places);
    return roundf(value * multiplier) / multiplier;
}
void write_file (const std::string &file, float *array, int row, int col){
    std::ofstream file_writer(file);
    std::stringstream text;
    // Write the first line with row and collum amount
    text << row << " " << col << std::endl;
    // Write the rest of the data in right format
    for(int i=0; i < row; i++){
        for(int j=0; j < col; j++){
            // Looks like the provided output.raw files has values rounded to 2 decimal points. Feels like this an cause some errors, but rerunning 
            text << round_up(array[i * col + j], 2)<< " ";
        }
        text << std::endl;
    }


    file_writer << text.str();
    file_writer.close();
}

bool validate_result(const std::string &result_file, const std::string &reference_file) {
   
    // Read result file
    int res_row;
    int res_col;
    float* res = read_file(result_file, &res_row, &res_col); 

    // Read reference file
    int ref_row;
    int ref_col;
    float* ref = read_file(reference_file, &ref_row, &ref_col); 

    // Check if reference file and result file both have different amount of rows and collums
    //  if so they cant be equal
    if (res_row != ref_row || ref_col != ref_col) {
        return false;
    }

    // Check if the values inside the files are the same (within a small margin of error)
    int row = res_row;
    int col = res_col;
    float max_err = 1e-3;


    for(int i=0; i < row; i++) {
        for(int j=0; j < col; j++) {
            float dif = std::abs(res[i * row + j] - ref[i * row + j]);
            if (dif > max_err){
                std::cout << "Difference found at: " << i << ", " << j <<std::endl;
                return false;
            }

        }
    }

   return true;
}



int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <case_number>" << std::endl;
        return 1;
    }
    
    int case_number = std::atoi(argv[1]);
    if (case_number < 0 || case_number > 9) {
        std::cerr << "Case number must be between 0 and 9" << std::endl;
        return 1;
    }
    // Construct file paths
    std::string folder = "data/" + std::to_string(case_number) + "/";
    std::string input0_file = folder + "input0.raw";
    std::string input1_file = folder + "input1.raw";
    std::string result_file = folder + "result.raw";
    std::string reference_file = folder + "output.raw";
    
    int m;
    int n;
    int p;
    // TODO Read input0.raw (matrix A)
    float *A = read_file(input0_file, &m, &n);

    // TODO Read input1.raw (matrix B)
    float *B = read_file(input1_file, &n, &p);

    // Allocate memory for result matrices
    float *C_naive = new float[m * p];
    float *C_blocked = new float[m * p];
    float *C_parallel = new float[m * p];

    // Measure performance of naive_matmul
    double start_time = omp_get_wtime();
    naive_matmul(C_naive, A, B, m, n, p);
    double naive_time = omp_get_wtime() - start_time;

    // TODO Write naive result to file
    write_file(result_file, C_naive, m, p);

    // Validate naive result
    bool naive_correct = validate_result(result_file, reference_file);
    if (!naive_correct) {
        std::cerr << "Naive result validation failed for case " << case_number << std::endl;
    }

    // Measure performance of blocked_matmul (use block_size = 32 as default)
    int block_size = 64;
    start_time = omp_get_wtime();
    blocked_matmul(C_blocked, A, B, m, n, p, block_size);
    double blocked_time = omp_get_wtime() - start_time;

    // TODO Write blocked result to file
    write_file(result_file, C_blocked, m, p);


    // Validate blocked result
    bool blocked_correct = validate_result(result_file, reference_file);
    if (!blocked_correct) {
        std::cerr << "Blocked result validation failed for case " << case_number << std::endl;
    }

    // Measure performance of parallel_matmul
    start_time = omp_get_wtime();
    parallel_matmul(C_parallel, A, B, m, n, p);
    double parallel_time = omp_get_wtime() - start_time;

    // TODO Write parallel result to file
    write_file(result_file, C_parallel, m, p);


    // Validate parallel result
    bool parallel_correct = validate_result(result_file, reference_file);
    if (!parallel_correct) {
        std::cerr << "Parallel result validation failed for case " << case_number << std::endl;
    }

    // Print performance results
    std::cout << "Case " << case_number << " (" << m << "x" << n << "x" << p << "):\n";
    std::cout << "Naive time: " << naive_time << " seconds\n";
    std::cout << "Blocked time: " << blocked_time << " seconds\n";
    std::cout << "Parallel time: " << parallel_time << " seconds\n";
    std::cout << "Blocked speedup: " << (naive_time / blocked_time) << "x\n";
    std::cout << "Parallel speedup: " << (naive_time / parallel_time) << "x\n";

    // Clean up
    delete[] A;
    delete[] B;
    delete[] C_naive;
    delete[] C_blocked;
    delete[] C_parallel;

    return 0;
}