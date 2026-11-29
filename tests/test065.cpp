// test065.cpp - row/column count with header index out of data size

#include <rapidcsv.h>
#include "unittest.h"

int main()
{
  int rv = 0;

  std::string csvEmpty = "";

  std::string path = unittest::TempPath();
  unittest::WriteFile(path, csvEmpty);

  try
  {
    // empty doc, column header index 0, no row header
    rapidcsv::Document doc1(path, rapidcsv::LabelParams(0, -1));
    unittest::ExpectEqual(size_t, doc1.GetRowCount(), 0);
    unittest::ExpectEqual(size_t, doc1.GetColumnCount(), 0);

    // empty doc, row header index 0, no row header
    rapidcsv::Document doc2(path, rapidcsv::LabelParams(-1, 0));
    unittest::ExpectEqual(size_t, doc2.GetRowCount(), 0);
    unittest::ExpectEqual(size_t, doc2.GetColumnCount(), 0);

    std::string csv =
      "-,A,B,C\n"
      "1,3,9,81\n"
      "2,4,16,256\n"
    ;

    // doc with three rows, column header index 10, no row header
    std::istringstream sstream3(csv);
    rapidcsv::Document doc3(sstream3, rapidcsv::LabelParams(10, -1));
    unittest::ExpectEqual(size_t, doc3.GetRowCount(), 0);
    unittest::ExpectEqual(size_t, doc3.GetColumnCount(), 0);

    // doc with three rows, row header index 10, no column header
    std::istringstream sstream4(csv);
    rapidcsv::Document doc4(sstream4, rapidcsv::LabelParams(-1, 10));
    unittest::ExpectEqual(size_t, doc4.GetRowCount(), 3);
    unittest::ExpectEqual(size_t, doc4.GetColumnCount(), 0);

    for (const int labelIdx : { std::numeric_limits<int>::max() - 1, std::numeric_limits<int>::max() })
    {
      // Maximum column-label rows leave no accessible data rows.
      std::istringstream sstream5(csv);
      rapidcsv::Document doc5(sstream5, rapidcsv::LabelParams(labelIdx, -1));
      unittest::ExpectEqual(size_t, doc5.GetRowCount(), 0);
      unittest::ExpectEqual(size_t, doc5.GetColumnCount(), 0);
      ExpectException(doc5.GetRow<std::string>(0), std::out_of_range);
      ExpectException(doc5.GetCell<std::string>(0, 0), std::out_of_range);

      // Maximum row-label columns leave no accessible data columns.
      std::istringstream sstream6(csv);
      rapidcsv::Document doc6(sstream6, rapidcsv::LabelParams(0, labelIdx));
      unittest::ExpectEqual(size_t, doc6.GetRowCount(), 2);
      unittest::ExpectEqual(size_t, doc6.GetColumnCount(), 0);
      unittest::ExpectTrue(doc6.GetColumnNames().empty());
      unittest::ExpectEqual(int, doc6.GetColumnIdx("-"), -1 - labelIdx);
      ExpectException(doc6.GetColumn<std::string>(0), std::out_of_range);
      ExpectException(doc6.GetCell<std::string>(0, 0), std::out_of_range);

      // Updating the row-name map must also handle the maximum column-label row.
      std::istringstream sstream7(csv);
      rapidcsv::Document doc7(sstream7, rapidcsv::LabelParams(labelIdx, 0));
      unittest::ExpectEqual(size_t, doc7.GetRowCount(), 0);
      unittest::ExpectEqual(size_t, doc7.GetColumnCount(), 0);
      unittest::ExpectEqual(int, doc7.GetRowIdx("1"), -1);

      std::istringstream sstream8(csv);
      rapidcsv::Document doc8(sstream8, rapidcsv::LabelParams(labelIdx, labelIdx));
      unittest::ExpectEqual(size_t, doc8.GetRowCount(), 0);
      unittest::ExpectEqual(size_t, doc8.GetColumnCount(), 0);
      unittest::ExpectTrue(doc8.GetColumn<std::string>(0).empty());
    }
  }
  catch (const std::exception& ex)
  {
    std::cout << "exception: " << ex.what() << std::endl;
    rv = 1;
  }

  unittest::DeleteFile(path);

  return rv;
}
