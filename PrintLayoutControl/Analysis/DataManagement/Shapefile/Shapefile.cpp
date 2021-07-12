#include "Shapefile.h"
#include "ShapefileReader.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Data::SqlClient;
using namespace System::Text;
using namespace System::Diagnostics;
using namespace System::IO;
using namespace MapWindow::Components;
using namespace MapWindow::Analysis::Logging;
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

				bool Shapefile::Copy(String ^sourceShapefileName, String ^destShapefileName)
				{
					List<String^> ^ParamList = gcnew List<String^>();
					ParamList->Add("sourceShapefileName: " + sourceShapefileName);
					ParamList->Add("destShapefileName: " + destShapefileName);
					LogManager::DefaultLogManager::PublicMethodEntered("MapWindow.Analysis.DataManagement.Shapefile", ParamList);
					if (sourceShapefileName == nullptr)
					{
						ArgumentNullException ^ex = gcnew ArgumentNullException("The first parameter, sourceShapefileName, cannot be null.");

						LogManager::DefaultLogManager::Exception(ex);
						throw ex;

					}
					if (destShapefileName == nullptr)
					{
						ArgumentNullException ^ex = gcnew ArgumentNullException("The second parameter, destShapefileName, cannot be null.");
						LogManager::DefaultLogManager::Exception(ex);
						throw ex;
					}

					Shapefile::Delete(destShapefileName);
					array<String^> ^Extensions = {".shx", ".dbf", ".prj", ".spx", ".sbn", ".xml", ".shp.xml"};
					try
					{
						FileSystemInfo ^fl;
						for (int I = 0; I <= Extensions->GetUpperBound(0); I++)
						{
							if (File::Exists(sourceShapefileName))
							{
								System::IO::File::Copy(sourceShapefileName, destShapefileName);
							}
							fl = gcnew FileInfo(destShapefileName);
							fl->Attributes = fl->Attributes & (System::IO::FileAttributes::Archive & System::IO::FileAttributes::ReadOnly);
							sourceShapefileName = System::IO::Path::ChangeExtension(sourceShapefileName, Extensions[I]);
							destShapefileName = System::IO::Path::ChangeExtension(destShapefileName, Extensions[I]);
						}
					}
					catch (Exception ^ex)
					{
						LogManager::DefaultLogManager::Exception(ex);
						throw ex;
					}
					LogManager::DefaultLogManager::PublicMethodLeft("MapWindow.Analysis.DataManagement.Shapefile");

					return true;
				}

				void Shapefile::Delete(String ^ShapefilePath)
				{
					List<String^> ^ParamList = gcnew List<String^>();
					ParamList->Add("ShapefilePath: " + ShapefilePath);
					LogManager::DefaultLogManager::PublicMethodEntered("MapWindow.Analysis.DataManagement.Shapefile.Delete", ParamList);

					String ^Filename, ^Directory;
					if (ShapefilePath == nullptr)
					{
						ArgumentNullException ^ex = gcnew ArgumentNullException("ShapefilePath cannot be null.");
						LogManager::DefaultLogManager::Exception(ex);
						throw ex;
					}
					Directory = System::IO::Path::GetDirectoryName(ShapefilePath);

					if (System::IO::Directory::Exists(Directory) == false)
					{
						System::IO::DirectoryNotFoundException ^ex = gcnew System::IO::DirectoryNotFoundException("The specified directory: " + Directory + " does not exist.");
						LogManager::DefaultLogManager::Exception(ex);
						throw ex;
					}
					Filename = ShapefilePath;

					try
					{
						if (System::IO::File::Exists(Filename))
						{
							System::IO::File::Delete(Filename);
						}
						Filename = System::IO::Path::ChangeExtension(Filename, ".shx");
						if (System::IO::File::Exists(Filename))
						{
							System::IO::File::Delete(Filename);
						}
						Filename = System::IO::Path::ChangeExtension(Filename, ".dbf");
						if (System::IO::File::Exists(Filename))
						{
							System::IO::File::Delete(Filename);
						}
						Filename = System::IO::Path::ChangeExtension(Filename, ".prj");
						if (System::IO::File::Exists(Filename))
						{
							System::IO::File::Delete(Filename);
						}
						Filename = System::IO::Path::ChangeExtension(Filename, ".spx");
						if (System::IO::File::Exists(Filename))
						{
							System::IO::File::Delete(Filename);
						}
						Filename = System::IO::Path::ChangeExtension(Filename, ".sbn");
						if (System::IO::File::Exists(Filename))
						{
							System::IO::File::Delete(Filename);
						}
						Filename = System::IO::Path::ChangeExtension(Filename, ".xml");
						if (System::IO::File::Exists(Filename))
						{
							System::IO::File::Delete(Filename);
						}
						Filename = System::IO::Path::ChangeExtension(Filename, ".shp.xml");
						if (System::IO::File::Exists(Filename))
						{
							System::IO::File::Delete(Filename);
						}
					}
					catch (Exception ^Ex)
					{
						LogManager::DefaultLogManager::Exception(Ex);
						throw Ex;
					}



					LogManager::DefaultLogManager::PublicMethodLeft("MapWindow.Analysis.DataManagement.Shapefile.Delete");
					return;
				}

				ShapeHandler ^Shapefile::GetShapeHandler(ShapeGeometryTypes ^type)
				{
					switch (type)
					{
						case ShapeGeometryTypes::Point:
						case ShapeGeometryTypes::PointM:
						case ShapeGeometryTypes::PointZ:
						case ShapeGeometryTypes::PointZM:
							return gcnew PointHandler();

						case ShapeGeometryTypes::Polygon:
						case ShapeGeometryTypes::PolygonM:
						case ShapeGeometryTypes::PolygonZ:
						case ShapeGeometryTypes::PolygonZM:
							return gcnew PolygonHandler();

						case ShapeGeometryTypes::LineString:
						case ShapeGeometryTypes::LineStringM:
						case ShapeGeometryTypes::LineStringZ:
						case ShapeGeometryTypes::LineStringZM:
							return gcnew MultiLineHandler();

						case ShapeGeometryTypes::MultiPoint:
						case ShapeGeometryTypes::MultiPointM:
						case ShapeGeometryTypes::MultiPointZ:
						case ShapeGeometryTypes::MultiPointZM:
							return gcnew MultiPointHandler();

						default:
							return nullptr;
					}
				}

				ShapeGeometryTypes ^Shapefile::GetShapeType(IGeometry ^geom)
				{
					if (dynamic_cast<IPoint^>(geom) != nullptr)
					{
						return ShapeGeometryTypes::Point;
					}
					if (dynamic_cast<IPolygon^>(geom) != nullptr)
					{
						return ShapeGeometryTypes::Polygon;
					}
					if (dynamic_cast<IMultiPolygon^>(geom) != nullptr)
					{
						return ShapeGeometryTypes::Polygon;
					}
					if (dynamic_cast<ILineString^>(geom) != nullptr)
					{
						return ShapeGeometryTypes::LineString;
					}
					if (dynamic_cast<IMultiLineString^>(geom) != nullptr)
					{
						return ShapeGeometryTypes::LineString;
					}
					if (dynamic_cast<IMultiPoint^>(geom) != nullptr)
					{
						return ShapeGeometryTypes::MultiPoint;
					}
					return ShapeGeometryTypes::NullShape;
				}

				ShapeGeometryTypes ^Shapefile::GetShapeType(IBasicGeometry ^geom)
				{
					if (dynamic_cast<IBasicPoint^>(geom) != nullptr)
					{
						return ShapeGeometryTypes::Point;
					}
					if (dynamic_cast<IBasicPolygon^>(geom) != nullptr)
					{
						return ShapeGeometryTypes::Polygon;
					}
					if (dynamic_cast<IBasicLineString^>(geom) != nullptr)
					{
						return ShapeGeometryTypes::LineString;
					}
					return ShapeGeometryTypes::NullShape;
				}

				ShapefileReader ^Shapefile::CreateDataReader(String ^filename, GeometryFactory ^geometryFactory)
				{
					if (filename == nullptr)
					{
						throw gcnew ArgumentNullException("filename");
					}
					if (geometryFactory == nullptr)
					{
						throw gcnew ArgumentNullException("geometryFactory");
					}
					ShapefileReader ^shpDataReader = gcnew ShapefileReader(filename,geometryFactory);
					return shpDataReader;
				}

				DataTable ^Shapefile::CreateDataTable(String ^filename, String ^tableName, GeometryFactory ^geometryFactory)
				{
					if (filename == nullptr)
					{
						throw gcnew ArgumentNullException("filename");
					}
					if (tableName == nullptr)
					{
						throw gcnew ArgumentNullException("tableName");
					}
					if (geometryFactory == nullptr)
					{
						throw gcnew ArgumentNullException("geometryFactory");
					}

					ShapefileReader ^shpfileDataReader = gcnew ShapefileReader(filename, geometryFactory);
					DataTable ^table = gcnew DataTable(tableName);

					// use ICustomTypeDescriptor to get the properies/ fields. This way we can get the 
					// length of the dbase char fields. Because the dbase char field is translated into a string
					// property, we lost the length of the field. We need to know the length of the
					// field when creating the table in the database.

					IEnumerator ^enumerator = shpfileDataReader->GetEnumerator();
					bool moreRecords = enumerator->MoveNext();
					ICustomTypeDescriptor ^typeDescriptor = safe_cast<ICustomTypeDescriptor^>(enumerator->Current);
					for each (PropertyDescriptor ^property_Renamed in typeDescriptor->GetProperties())
					{
						ColumnStructure ^column = safe_cast<ColumnStructure^>(property_Renamed);
						Type ^fieldType = column->PropertyType;
						DataColumn ^datacolumn = gcnew DataColumn(column->Name, fieldType);
						if (fieldType == String::typeid)
						{
							// use MaxLength to pass the length of the field in the dbase file
							datacolumn->MaxLength = column->Length;
						}
						table->Columns->Add(datacolumn);
					}

					// add the rows - need a do-while loop because we read one row in order to determine the fields
					int iRecordCount = 0;
					array<Object^> ^values = gcnew array<Object^>(shpfileDataReader->FieldCount);
					do
					{
						iRecordCount++;
						shpfileDataReader->GetValues(values);
						table->Rows->Add(values);
						moreRecords = enumerator->MoveNext();
					} while (moreRecords);
					return table;
				}

				int Shapefile::ImportShapefile(String ^filename, String ^connectionstring, String ^tableName)
				{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (SqlConnection connection = new SqlConnection(connectionstring))
					SqlConnection ^connection = gcnew SqlConnection(connectionstring);
					try
					{
						int rowsAdded = -1;
						PrecisionModel ^pm = gcnew PrecisionModel();
						GeometryFactory ^geometryFactory = gcnew GeometryFactory(pm, -1);

						DataTable ^shpDataTable = Shapefile::CreateDataTable(filename, tableName, geometryFactory);
						String ^createTableSql = CreateDbTable(shpDataTable, true);

						SqlCommand ^createTableCommand = gcnew SqlCommand(createTableSql, connection);
						connection->Open();
						createTableCommand->ExecuteNonQuery();

						String ^sqlSelect = String::Format("select * from {0}", tableName);
						SqlDataAdapter ^selectCommand = gcnew SqlDataAdapter(sqlSelect, connection);

						// use a data adaptor - saves donig the inserts ourselves
						SqlDataAdapter ^dataAdapter = gcnew SqlDataAdapter();
						dataAdapter->SelectCommand = gcnew SqlCommand(sqlSelect, connection);
						SqlCommandBuilder ^custCB = gcnew SqlCommandBuilder(dataAdapter);
						DataSet ^ds = gcnew DataSet();

						// fill dataset
						dataAdapter->Fill(ds, shpDataTable->TableName);

						// copy rows from our datatable to the empty table in the DataSet
						int i = 0;
						for each (DataRow ^row in shpDataTable->Rows)
						{
							DataRow ^newRow = ds->Tables[0].NewRow();
							newRow->ItemArray = row->ItemArray;
							//gotcha! - new row still needs to be added to the table.
							//NewRow() just creates a new row with the same schema as the table. It does
							//not add it to the table.
							ds->Tables[0].Rows->Add(newRow);
							i++;
						}

						// update all the rows in batch
						rowsAdded = dataAdapter->Update(ds, shpDataTable->TableName);
						int iRows = shpDataTable->Rows->Count;
						Debug::Assert(rowsAdded != iRows, String::Format("{0} of {1} rows were added to the database.", rowsAdded, shpDataTable->Rows->Count));

						return rowsAdded;
					}
					finally
					{
						delete connection;
					}
				}

				String ^Shapefile::CreateDbTable(DataTable ^table, bool deleteExisting)
				{
					StringBuilder ^sb = gcnew StringBuilder();
					if (deleteExisting)
					{
						sb->AppendFormat("if exists (select * from dbo.sysobjects where id = object_id(N'[dbo].[{0}]') and OBJECTPROPERTY(id, N'IsUserTable') = 1)\n",table->TableName);
						sb->AppendFormat("drop table [dbo].[{0}]\n",table->TableName);
					}

					sb->AppendFormat("CREATE TABLE [dbo].[{0}] ( \n",table->TableName);
					for (int i = 0; i < table->Columns->Count; i++)
					{
						String ^type = GetDbType(table->Columns[i].DataType, table->Columns[i]->MaxLength);
						String ^columnName = table->Columns[i].ColumnName;
						if (columnName == "PRIMARY")
						{
							columnName = "DBF_PRIMARY";
							Debug::Assert(false, "Shp2Db: Column PRIMARY renamed to PRIMARY.");
							Trace::WriteLine("Shp2Db: Column PRIMARY renamed to PRIMARY.");
						}
						sb->AppendFormat("[{0}] {1} ", columnName, type);

						// the unique id column cannot be null
						if (i == 1)
						{
							sb->Append(" NOT NULL ");
						}
						if (i + 1 != table->Columns->Count)
						{
							sb->Append(",\n");
						}
					}
					sb->Append(")\n");

					// the DataSet update stuff requires a unique column - so give it the row colum that we added
					//sb.AppendFormat("ALTER TABLE [dbo].[{0}] WITH NOCHECK ADD CONSTRAINT [PK_{0}] PRIMARY KEY CLUSTERED ([{1}])  ON [PRIMARY]\n",table.TableName, table.Columns[1].ColumnName);
					return sb->ToString();
				}

				String ^Shapefile::GetDbType(Type ^type, int length)
				{
					if (type == double::typeid)
					{
						return "real";
					}
					else if (type == float::typeid)
					{
						return "float";
					}
					else if (type == String::typeid)
					{
						return String::Format("nvarchar({0}) ", length);
					}
					else if (type == array<Byte>::typeid)
					{
						return "image";
					}
					else if (type == int::typeid)
					{
						return "int";
					}
					else if (type == array<Char>::typeid)
					{
						return String::Format("nvarchar({0}) ", length);
					}
					throw gcnew NotSupportedException("Need to add the SQL type for " + type->Name);
				}
			}
		}
	}
}
