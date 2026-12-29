// test081.cpp - generate new document with insert column

#include <rapidcsv.h>
#include "unittest.h"

int main()
{
  int rv = 0;

  std::string csvref =
    ",A,B,C,D\n"
    "0,2,4,16,256\n"
    "1,3,9,81,6561\n"
    "2,4,16,256,65536\n"
    "3,5,25,625,390625\n"
  ;

  std::string path = unittest::TempPath();

  try
  {
    rapidcsv::Document doc("", rapidcsv::LabelParams(0, 0), rapidcsv::SeparatorParams(',', false, false));

    doc.InsertColumn(0, std::vector<int>({ 4, 9, 16, 25 }), "B");
    doc.InsertColumn(0, std::vector<int>({ 2, 3, 4, 5 }), "A");

    doc.InsertColumn<int>(2);
    doc.SetColumn(2, std::vector<int>({ 16, 81, 256, 625 }));
    doc.SetColumnName(2, "C");

    doc.InsertColumn(3, std::vector<int>({ 256, 6561, 65536, 390625 }), "D");

    std::vector<int> ints = doc.GetColumn<int>("B");
    unittest::ExpectEqual(size_t, ints.size(), 4);
    unittest::ExpectEqual(int, ints.at(0), 4);
    unittest::ExpectEqual(int, ints.at(1), 9);

    doc.SetRowName(0, "0");
    doc.SetRowName(1, "1");
    doc.SetRowName(2, "2");
    doc.SetRowName(3, "3");

    doc.Save(path);

    std::string csvread = unittest::ReadFile(path);

    unittest::ExpectEqual(std::string, csvref, csvread);

    // Column labels only, should not add extra columns
    {
      rapidcsv::Document doc2("", rapidcsv::LabelParams(0, -1), rapidcsv::SeparatorParams(',', false, false));
      doc2.InsertColumn(0, std::vector<int>({ 1, 2 }), "A");
      unittest::ExpectEqual(size_t, doc2.GetColumnCount(), 1);
      std::ostringstream output;
      doc2.Save(output);
      unittest::ExpectEqual(std::string, output.str(), "A\n1\n2\n");
    }

    // Row labels only, should make room for the row label column
    {
      rapidcsv::Document doc2("", rapidcsv::LabelParams(-1, 0), rapidcsv::SeparatorParams(',', false, false));
      doc2.InsertColumn(0, std::vector<int>({ 1, 2 }));
      unittest::ExpectEqual(size_t, doc2.GetColumnCount(), 1);
      std::ostringstream output;
      doc2.Save(output);
      unittest::ExpectEqual(std::string, output.str(), ",1\n,2\n");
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
