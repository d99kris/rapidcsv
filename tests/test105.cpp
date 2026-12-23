// test105.cpp - SetColumnName / SetRowName stale label cleanup

#include <rapidcsv.h>
#include "unittest.h"

int main()
{
  int rv = 0;

  std::string csv =
    "name,value\n"
    "row1,100\n"
    "row2,200\n"
  ;

  std::string path = unittest::TempPath();
  unittest::WriteFile(path, csv);

  try
  {
    // Test 1: SetColumnName removes old name from map
    {
      rapidcsv::Document doc(path, rapidcsv::LabelParams(0, 0));

      unittest::ExpectEqual(int, doc.GetColumnIdx("value"), 0);
      doc.SetColumnName(0, "price");
      unittest::ExpectEqual(int, doc.GetColumnIdx("price"), 0);
      unittest::ExpectEqual(int, doc.GetColumnIdx("value"), -1);
    }

    // Test 2: SetRowName removes old name from map
    {
      rapidcsv::Document doc(path, rapidcsv::LabelParams(0, 0));

      unittest::ExpectEqual(int, doc.GetRowIdx("row1"), 0);
      doc.SetRowName(0, "item1");
      unittest::ExpectEqual(int, doc.GetRowIdx("item1"), 0);
      unittest::ExpectEqual(int, doc.GetRowIdx("row1"), -1);
    }

    // Test 3: Data access by new name works correctly
    {
      rapidcsv::Document doc(path, rapidcsv::LabelParams(0, 0));

      doc.SetColumnName(0, "price");
      unittest::ExpectEqual(std::string, doc.GetCell<std::string>("price", "row1"), "100");

      doc.SetRowName(0, "item1");
      unittest::ExpectEqual(std::string, doc.GetCell<std::string>("price", "item1"), "100");
    }

    // Test 4: Swapping names keeps both in map
    {
      std::istringstream input("id,A,B\nr1,1,2\nr2,3,4\n");
      rapidcsv::Document doc(input, rapidcsv::LabelParams(0, 0));

      doc.SetColumnName(0, "B");
      doc.SetColumnName(1, "A");
      unittest::ExpectEqual(int, doc.GetColumnIdx("B"), 0);
      unittest::ExpectEqual(int, doc.GetColumnIdx("A"), 1);

      doc.SetRowName(0, "r2");
      doc.SetRowName(1, "r1");
      unittest::ExpectEqual(int, doc.GetRowIdx("r2"), 0);
      unittest::ExpectEqual(int, doc.GetRowIdx("r1"), 1);

      unittest::ExpectEqual(int, doc.GetCell<int>("B", "r2"), 1);
      unittest::ExpectEqual(int, doc.GetCell<int>("A", "r1"), 4);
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
