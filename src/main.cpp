#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <unordered_set>
#include <vector>

#include "Evaluator.h"
#include "Indexer.h"
#include "Searcher.h"

namespace fs = std::filesystem;

std::string extractTextFromPDF(const std::string &filepath) {
  std::string result;

  std::string command = "pdftotext \"" + filepath + "\" -";

  std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(command.c_str(), "r"),
                                                pclose);
  if (!pipe) {
    throw std::runtime_error("popen() failed!");
  }
  char buffer[256];
  while (fgets(buffer, sizeof(buffer), pipe.get()) != nullptr) {
    result += buffer;
  }
  return result;
}

std::string readFileContent(const fs::path &filepath) {
  std::string ext = filepath.extension().string();

  std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

  if (ext == ".pdf") {
    return extractTextFromPDF(filepath.string());
  } else {

    std::ifstream file(filepath);
    if (!file.is_open())
      return "";
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
  }
}

int main() {
  Indexer indexer;

  std::string target_folder = "PAPER";

  std::cout << "Mencari dokumen di folder: " << target_folder << " ...\n";

  if (!fs::exists(target_folder) || !fs::is_directory(target_folder)) {
    std::cerr << "Error: Folder '" << target_folder << "' tidak ditemukan!\n";
    std::cerr << "Pastikan Anda menjalankan program dari folder 'build' dan "
                 "folder 'PAPER' berada sejajar dengan 'build'.\n";
    return 1;
  }

  int doc_id_counter = 1;

  for (const auto &entry : fs::directory_iterator(target_folder)) {
    if (entry.is_regular_file()) {
      std::string filename = entry.path().filename().string();

      std::string ext = entry.path().extension().string();
      std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
      if (ext != ".pdf" && ext != ".txt")
        continue;

      std::cout << "Membaca file: " << filename << " ... ";

      try {
        std::string content = readFileContent(entry.path());
        if (!content.empty()) {
          indexer.addDocument(doc_id_counter++, filename, content);
          std::cout << "[OK]\n";
        } else {
          std::cout << "[KOSONG/GAGAL]\n";
        }
      } catch (const std::exception &e) {
        std::cout << "[ERROR: " << e.what() << "]\n";
      }
    }
  }

  if (indexer.getTotalDocument() == 0) {
    std::cerr
        << "Tidak ada dokumen teks/PDF yang berhasil di-index. Keluar...\n";
    return 1;
  }

  indexer.finalizedIndex();
  std::cout << "\nIndexing selesai. Total dokumen: "
            << indexer.getTotalDocument() << "\n\n";

  Searcher searcher(indexer);

  std::string query;
  std::cout << "=========================================\n";
  std::cout << "Mesin Pencari Dokumen PDF Aktif!\n";
  std::cout << "Ketik 'exit' atau 'keluar' untuk berhenti.\n";
  std::cout << "=========================================\n";

  while (true) {
    std::cout << "\nMasukkan kata kunci pencarian: ";
    std::getline(std::cin, query);

    if (query == "exit" || query == "keluar")
      break;
    if (query.empty())
      continue;

    auto results = searcher.search(query);
    std::cout << "Hasil Pencarian untuk: \"" << query << "\"\n";

    if (results.empty()) {
      std::cout << " - Tidak ditemukan dokumen yang relevan.\n";
    } else {
      for (const auto &res : results) {
        std::cout << " - " << indexer.getDocuemtnName(res.first)
                  << " (Score Cosine: " << res.second << ")\n";
      }
    }
  }

  return 0;
}
