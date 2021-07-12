#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { ref class ShapefileHeader; } } } }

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
				/// <summary>
				/// Creates a IDataReader that can be used to enumerate through an ESRI shape file.
				/// </summary>
				/// <remarks>	
				/// To create a ShapefileDataReader, use the static methods on the Shapefile class.
				/// </remarks>
				public ref class ShapefileReader : IDataReader, IDataRecord, IEnumerable
				{
					/// <summary>
					/// 
					/// </summary>
				internal:
					ref class ShapefileDataReaderEnumerator : IEnumerator
					{
					private:
						ShapefileReader ^_parent;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="parent"></param>
					public:
						ShapefileDataReaderEnumerator(ShapefileReader ^parent);

						/// <summary>
						/// 
						/// </summary>
						virtual void Reset() sealed;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual bool MoveNext() sealed;

						/// <summary>
						/// 
						/// </summary>
						property Object ^Current
						{
							virtual Object ^get() sealed;
						}
					};

				private:
					bool _open = false;
					array<FieldDescriptor^> ^_dbaseFields;
					ArrayList ^_columnValues;
					dBaseReader ^_dbfReader;
					ShapeReader ^_shpReader;
					IEnumerator ^_dbfEnumerator;
					IEnumerator ^_shpEnumerator;
					GeometryFactory ^_geometryFactory;
					ShapefileHeader ^_ShapeHeader;
					dBaseHeader ^_dbfHeader;
					bool _moreRecords = false;
					int _recordCount = 0;

					Geometry ^geometry = nullptr;

					/// <summary>
					/// Return geometry feature of the shapefile.
					/// </summary>
				public:
					property Geometry ^Geometry
					{
						Geometry ^get();
					}

					/// <summary>
					/// Initializes a new instance of the ShapefileDataReader class.
					/// </summary>
					/// <param name="filename">The shapefile to read (minus the .shp extension)</param>
					///<param name="geometryFactory">The GeometryFactory to use.</param>
					ShapefileReader(String ^filename, GeometryFactory ^geometryFactory);

					/// <summary>
					/// Advances the data reader to the next result, when reading the shapefile.
					/// </summary>
					/// <returns>false</returns>
					bool NextResult();

					/// <summary>
					/// Closes the IDataReader 0bject.
					/// </summary>
					void Close();

					/// <summary>
					/// Advances the IDataReader to the next record.
					/// </summary>
					/// <returns>true if there are more rows; otherwise, false.</returns>
					bool Read();

					/// <summary>
					/// Returns a DataTable that describes the column metadata of the IDataReader.
					/// </summary>
					/// <returns>A DataTable that describes the column metadata.</returns>
					System::Data::DataTable ^GetSchemaTable();

					/// <summary>
					/// Not applicable for this data reader.
					/// </summary>
					/// <value>Always -1 for this data reader.</value>
					property int RecordsAffected
					{
						/*
						* RecordsAffected is only applicable to batch statements
						* that include inserts/updates/deletes. The sample always
						* returns -1.
						*/
						int get();
					}

					/// <summary>
					/// Gets a value indicating whether the data reader is closed.
					/// </summary>
					/// <value>true if the data reader is closed; otherwise, false.</value>
					/// <remarks>IsClosed and RecordsAffected are the only properties that you can call after the IDataReader is closed.</remarks>
					property bool IsClosed
					{
						bool get();
					}

					/// <summary>
					/// Always return a value of zero since nesting is not supported.
					/// </summary>
					/// <value>The level of nesting.</value>
					/// <remarks>The outermost table has a depth of zero.</remarks>
					property int Depth
					{
						int get();
					}

					/// <summary>
					/// Gets the numbers of records in the Shapefile.
					/// </summary>
					property int RecordCount
					{
						int get();
					}

					/// <summary>
					/// 
					/// </summary>
					~ShapefileReader();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					int GetInt32(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					Object ^GetValue(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					bool IsDBNull(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <param name="fieldOffset"></param>
					/// <param name="buffer"></param>
					/// <param name="bufferoffset"></param>
					/// <param name="length"></param>
					/// <returns></returns>
					Int64 GetBytes(int i, Int64 fieldOffset, array<Byte> ^buffer, int bufferoffset, int length);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					Byte GetByte(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					System::Type ^GetFieldType(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					Decimal GetDecimal(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="values"></param>
					/// <returns></returns>
					int GetValues(array<Object^> ^values);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					String ^GetName(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					Int64 GetInt64(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					double GetDouble(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					bool GetBoolean(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					System::Guid GetGuid(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					System::DateTime GetDateTime(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="name"></param>
					/// <returns></returns>
					int GetOrdinal(String ^name);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					String ^GetDataTypeName(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					float GetFloat(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					System::Data::IDataReader ^GetData(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <param name="fieldoffset"></param>
					/// <param name="buffer"></param>
					/// <param name="bufferoffset"></param>
					/// <param name="length"></param>
					/// <returns></returns>
					Int64 GetChars(int i, Int64 fieldoffset, array<Char> ^buffer, int bufferoffset, int length);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					String ^GetString(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					Char GetChar(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					short GetInt16(int i);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="name"></param>
					/// <returns></returns>
					property Object ^default[String^]
					{
						Object ^get(String ^name);
					}

					/// <summary>
					/// 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					property Object ^default[int]
					{
						Object ^get(int i);
					}

					/// <summary>
					/// 
					/// </summary>
					property int FieldCount
					{
						int get();
					}

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
					virtual System::Collections::IEnumerator ^GetEnumerator() sealed;

					/// <summary>
					/// Gets the header for the Shapefile.
					/// </summary>
					property ShapefileHeader ^ShapeHeader
					{
						ShapefileHeader ^get();
					}

					/// <summary>
					/// Gets the header for the Dbase file.
					/// </summary>
					property dBaseHeader ^DbaseHeader
					{
						dBaseHeader ^get();
					}

					/// <summary>
					/// Implementation specific methods.
					/// </summary>
					/// <param name="strA"></param>
					/// <param name="strB"></param>
					/// <returns></returns>
				private:
					int CultureAwareCompare(String ^strA, String ^strB);
				};
			}
		}
	}
}
