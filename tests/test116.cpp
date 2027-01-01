// test116.cpp - get column and row names of empty document and short rows

#include <rapidcsv.h>
#include "unittest.h"

int main()
{
  int rv = 0;

  try
  {
    // Empty document has no column or row names.
    {
      rapidcsv::Document doc;
      unittest::ExpectEqual(size_t, doc.GetColumnNames().size(), size_t(0));
      unittest::ExpectEqual(size_t, doc.GetRowNames().size(), size_t(0));
    }

    // Column label row beyond the available data has no column names.
    {
      std::istringstream input("a,b\n1,2\n");
      rapidcsv::Document doc(input, rapidcsv::LabelParams(5, -1));
      unittest::ExpectEqual(size_t, doc.GetColumnNames().size(), size_t(0));
    }

    // A data row too short to hold a row label has an empty row name,
    // keeping one entry per data row.
    {
      std::istringstream input(",A,B\nx,r1,2\ny\n");
      rapidcsv::Document doc(input, rapidcsv::LabelParams(0, 1));
      std::vector<std::string> rowNames = doc.GetRowNames();
      unittest::ExpectEqual(size_t, rowNames.size(), size_t(2));
      unittest::ExpectEqual(std::string, rowNames[0], "r1");
      unittest::ExpectEqual(std::string, rowNames[1], "");
    }
  }
  catch (const std::exception& ex)
  {
    std::cout << "exception: " << ex.what() << std::endl;
    rv = 1;
  }

  return rv;
}
