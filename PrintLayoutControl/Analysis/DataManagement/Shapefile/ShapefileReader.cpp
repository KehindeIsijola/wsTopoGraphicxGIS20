#include "ShapefileReader.h"
#include "ShapefileHeader.h"

using namespace System;
using namespace System::Collections;
using namespace System::IO;
using namespace System::Data;
using namespace System::Diagnostics;
using namespace System::Globalization;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::DataManagement::Shapefile::Shape;
using namespace MapWindow::Analysis::DataManagement::Shapefile::dBase;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{

				ShapefileReader::ShapefileDataReaderEnumerator::ShapefileDataReaderEnumerator(ShapefileReader ^parent)
				{
					_parent = parent;
				}

				void ShapefileReader::ShapefileDataReaderEnumerator::Reset()
				{
					throw gcnew NotImplementedException();
				}

				bool ShapefileReader::ShapefileDataReaderEnumerator::MoveNext()
				{
					return _parent->Read();
				}

				Object ^ShapefileReader::ShapefileDataReaderEnumerator::Current::get()
				{
					return RowStructure(_parent->_dbaseFields, _parent->_columnValues);
				}

				Geometry ^ShapefileReader::Geometry::get()
				{
					return geometry;
				}

				ShapefileReader::ShapefileReader(String ^filename, GeometryFactory ^geometryFactory)
				{
					if (filename == nullptr)
					{
						throw gcnew ArgumentNullException("filename");
					}
					if (geometryFactory == nullptr)
					{
						throw gcnew ArgumentNullException("geometryFactory");
					}
					_geometryFactory = geometryFactory;
					_open = true;

					if (filename->ToLower()->EndsWith(".shp"))
					{
						filename = filename->ToLower()->Replace(".shp",String::Empty);
					}

					 _dbfReader = gcnew dBaseReader(filename + ".dbf");
					 _shpReader = gcnew ShapeReader(filename + ".shp", geometryFactory);

					_dbfHeader = _dbfReader->GetHeader();
					_recordCount = _dbfHeader->NumRecords;

					// copy dbase fields to our own array. Insert into the first position, the shape column
					_dbaseFields = gcnew array<FieldDescriptor^>(_dbfHeader->Fields->Length + 1);
					_dbaseFields[0] = FieldDescriptor::ShapeField();
					for (int i = 0; i < _dbfHeader->Fields->Length; i++)
					{
						_dbaseFields[i + 1] = _dbfHeader->Fields[i];
					}

					_ShapeHeader = _shpReader->Header;
					_dbfEnumerator = _dbfReader->GetEnumerator();
					_shpEnumerator = _shpReader->GetEnumerator();
					_moreRecords = true;
				}

				bool ShapefileReader::NextResult()
				{
					return false;
				}

				void ShapefileReader::Close()
				{
					_open = false;
				}

				bool ShapefileReader::Read()
				{
					bool moreDbfRecords = _dbfEnumerator->MoveNext();
					bool moreShpRecords = _shpEnumerator->MoveNext();

					if (!moreDbfRecords)
					{
						int a = 0;
						a++;
					}
					if (!moreShpRecords)
					{
						int b = 0;
						b++;
					}
					_moreRecords = moreDbfRecords && moreShpRecords;

					// get current shape 
					geometry = safe_cast<Geometry^>(_shpEnumerator->Current);

					// get current dbase record
					_columnValues = safe_cast<ArrayList^>(_dbfEnumerator->Current);

					return _moreRecords; // moreDbfRecords && moreShpRecords;
				}

				System::Data::DataTable ^ShapefileReader::GetSchemaTable()
				{
					throw gcnew NotSupportedException();
				}

				int ShapefileReader::RecordsAffected::get()
				{
					return -1;
				}

				bool ShapefileReader::IsClosed::get()
				{
					return !_open;
				}

				int ShapefileReader::Depth::get()
				{
					return 0;
				}

				int ShapefileReader::RecordCount::get()
				{
					return _recordCount;
				}

				ShapefileReader::~ShapefileReader()
				{
					if (!IsClosed)
					{
						Close();
					}
				}

				int ShapefileReader::GetInt32(int i)
				{
					return safe_cast<int>(_columnValues[i]);
				}

				Object ^ShapefileReader::GetValue(int i)
				{
					return _columnValues[i];
				}

				bool ShapefileReader::IsDBNull(int i)
				{
					return GetValue(i) == nullptr;
				}

				Int64 ShapefileReader::GetBytes(int i, Int64 fieldOffset, array<Byte> ^buffer, int bufferoffset, int length)
				{
					return 0;
				}

				Byte ShapefileReader::GetByte(int i)
				{
					return 0;
				}

				System::Type ^ShapefileReader::GetFieldType(int i)
				{
					return _dbaseFields[i]->Type;
				}

				Decimal ShapefileReader::GetDecimal(int i)
				{
					return 0;
				}

				int ShapefileReader::GetValues(array<Object^> ^values)
				{
					int i = 0;
					for (i = 0; i < values->Length; i++)
					{
						values[i] = _columnValues[i];
					}
					return i;
				}

				String ^ShapefileReader::GetName(int i)
				{
					return this->_dbaseFields[i]->Name;
				}

				Int64 ShapefileReader::GetInt64(int i)
				{
					return safe_cast<Int64>(_columnValues[i]);
				}

				double ShapefileReader::GetDouble(int i)
				{
					return safe_cast<double>(_columnValues[i]);
				}

				bool ShapefileReader::GetBoolean(int i)
				{
					return safe_cast<bool>(_columnValues[i]);
				}

				System::Guid ShapefileReader::GetGuid(int i)
				{
					return System::Guid();
				}

				System::DateTime ShapefileReader::GetDateTime(int i)
				{
					return System::DateTime();
				}

				int ShapefileReader::GetOrdinal(String ^name)
				{
					for (int i = 0; i < _dbfReader->GetHeader()->NumFields; i++)
					{
						if (0 == CultureAwareCompare(_dbfReader->GetHeader()->Fields[i]->Name,name))
						{
							return i;
						}
					}
					// Throw an exception if the ordinal cannot be found.
					throw gcnew IndexOutOfRangeException("Could not find specified column in results.");
				}

				String ^ShapefileReader::GetDataTypeName(int i)
				{
					return _dbaseFields[i]->Type->ToString();
				}

				float ShapefileReader::GetFloat(int i)
				{
					return safe_cast<float>(_columnValues[i]);
				}

				System::Data::IDataReader ^ShapefileReader::GetData(int i)
				{
					/*
					* The sample code does not support this method. Normally,
					* this would be used to expose nested tables and
					* other hierarchical data.
					*/
					throw gcnew NotSupportedException("GetData not supported.");
				}

				Int64 ShapefileReader::GetChars(int i, Int64 fieldoffset, array<Char> ^buffer, int bufferoffset, int length)
				{
					//HACK:
					String ^str = _columnValues[i]->ToString();
					str->CopyTo(safe_cast<int>(fieldoffset), buffer, 0, length);
					return length;
				}

				String ^ShapefileReader::GetString(int i)
				{
					return _columnValues[i]->ToString();
				}

				Char ShapefileReader::GetChar(int i)
				{
					return safe_cast<Char>(_columnValues[i]);
				}

				short ShapefileReader::GetInt16(int i)
				{
					return safe_cast<short>(_columnValues[i]);
				}

				Object ^ShapefileReader::default::get(String ^name)
				{
					// add one allow for the fact the first column is the WKB geometry
					return _columnValues[this->GetOrdinal(name) + 1];
				}

				Object ^ShapefileReader::default::get(int i)
				{
					return _columnValues[i];
				}

				int ShapefileReader::FieldCount::get()
				{
					return _dbaseFields->Length;
				}

				System::Collections::IEnumerator ^ShapefileReader::GetEnumerator()
				{
					return gcnew ShapefileDataReaderEnumerator(this);
				}

				ShapefileHeader ^ShapefileReader::ShapeHeader::get()
				{
					return _ShapeHeader;
				}

				dBaseHeader ^ShapefileReader::DbaseHeader::get()
				{
					return this->_dbfHeader;
				}

				int ShapefileReader::CultureAwareCompare(String ^strA, String ^strB)
				{
					return CultureInfo::CurrentCulture->CompareInfo->Compare(strA, strB, CompareOptions::IgnoreKanaType | CompareOptions::IgnoreWidth | CompareOptions::IgnoreCase);
				}
			}
		}
	}
}
