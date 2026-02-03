// idct_testbench.cpp

#include <iostream>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include "idct1024.h"

#define TOL 1e-4f

int main() {
    int errors = 0;

    float in_dct[DCT_LENGTH];
    float out_idct[DCT_LENGTH];
    float exp_idct[DCT_LENGTH];

    // 1) Open files
    std::ifstream coeffFile("input_dct.txt");      // 1024 DCT coefficients
    std::ifstream expectFile("idct_expected.txt"); // 1024 expected time‑domain samples

    if (!coeffFile || !expectFile) {
        std::cerr << "Error: could not open input_dct.txt or expected_idct.txt\n";
        return -1;
    }

    // 2) Read DCT coefficients
    for (int i = 0; i < DCT_LENGTH; ++i) {
        coeffFile >> in_dct[i];
    }
    coeffFile.close();

    // 3) Call IDCT
    idct(in_dct, out_idct);

    // 4) (Optional) dump your result for external inspection
    std::ofstream dbgOut("out_idct.txt");
    if (!dbgOut) {
        std::cerr << "Error: could not open out_idct.txt for writing\n";
        return -1;
    }
    for (int i = 0; i < DCT_LENGTH; ++i) {
        dbgOut << out_idct[i] << "\n";
    }
    dbgOut.close();

    // 5) Read expected reconstructed samples
    for (int i = 0; i < DCT_LENGTH; ++i) {
        expectFile >> exp_idct[i];
    }
    expectFile.close();

    // 6) Compare
    for (int i = 0; i < DCT_LENGTH; ++i) {
        float diff = std::fabs(out_idct[i] - exp_idct[i]);
        if (diff > TOL) {
            ++errors;
            std::cout << "Index " << i
                      << " MISMATCH: got " << out_idct[i]
                      << ", expected " << exp_idct[i]
                      << " (norm=" << diff << ")\n";
        } else {
            std::cout << "Index " << i
                      << " got " << out_idct[i]
                      << ", expected " << exp_idct[i]
                      << " (norm=" << diff << ")\n";
        }
    }

    // 7) Final report
    if (errors == 0) {
        std::cout << "IDCT TEST: PASS\n";
    } else {
        std::cout << "IDCT TEST: FAIL (" << errors << " mismatches)\n";
    }

    return errors;
}
