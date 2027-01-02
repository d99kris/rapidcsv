// test117.cpp - saving a document with a single empty column keeps the row

#include <rapidcsv.h>
#include "unittest.h"

int main()
{
  int rv = 0;

  try
  {
    const std::string csv = "a\n\"\"\nb\n";
    const std::string path = unittest::TempPath();
    unittest::WriteFile(path, csv);

    rapidcsv::Document doc(path, rapidcsv::LabelParams(-1, -1),
                           rapidcsv::SeparatorParams(',', false, false, true));
    unittest::ExpectEqual(size_t, doc.GetRowCount(), 3);
    unittest::ExpectEqual(std::string, doc.GetCell<std::string>(0, 1), "");

    const std::string outPath = unittest::TempPath();
    doc.Save(outPath);

    rapidcsv::Document reread(outPath, rapidcsv::LabelParams(-1, -1),
                              rapidcsv::SeparatorParams(',', false, false, true),
                              rapidcsv::ConverterParams(),
                              rapidcsv::LineReaderParams(false, '#', true));
    unittest::ExpectEqual(size_t, reread.GetRowCount(), 3);
    unittest::ExpectEqual(std::string, reread.GetCell<std::string>(0, 1), "");

    unittest::DeleteFile(path);
    unittest::DeleteFile(outPath);
  }
  catch (const std::exception& ex)
  {
    std::cout << "exception: " << ex.what() << std::endl;
    rv = 1;
  }

  return rv;
}
