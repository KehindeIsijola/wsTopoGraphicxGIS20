#include "FieldDescriptor.h"

using namespace System;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{
				namespace dBase
				{

					Char FieldDescriptor::GetDbaseType(System::Type ^type)
					{
						FieldDescriptor ^dbaseColumn = gcnew FieldDescriptor();
						if (type == String::typeid)
						{
							return 'C';
						}
						else if (type == double::typeid)
						{
						}
						else if (type == float::typeid)
						{
						}
						else if (type == bool::typeid)
						{
							return 'L';
						}
						else if (type == DateTime::typeid)
						{
							return 'D';
						}
						throw gcnew NotSupportedException(String::Format("{0} does not have a corresponding dbase type.", type->Name));
					}

					FieldDescriptor ^FieldDescriptor::ShapeField()
					{
						FieldDescriptor ^shpfield = gcnew FieldDescriptor();
						shpfield->Name = "Geometry";
						shpfield->_type = 'B';
						return shpfield;
					}

					FieldDescriptor ^FieldDescriptor::IdField()
					{
						FieldDescriptor ^shpfield = gcnew FieldDescriptor();
						shpfield->Name = "Row";
						shpfield->_type = 'I';
						return shpfield;
					}

					String ^FieldDescriptor::Name::get()
					{
						return _name;
					}

					void FieldDescriptor::Name::set(String ^value)
					{
						_name = value;
					}

					Char FieldDescriptor::DbaseType::get()
					{
						return _type;
					}

					void FieldDescriptor::DbaseType::set(Char value)
					{
						_type = value;
					}

					int FieldDescriptor::DataAddress::get()
					{
						return _dataAddress;
					}

					void FieldDescriptor::DataAddress::set(int value)
					{
						_dataAddress = value;
					}

					int FieldDescriptor::Length::get()
					{
						return _length;
					}

					void FieldDescriptor::Length::set(int value)
					{
						_length = value;
					}

					int FieldDescriptor::DecimalCount::get()
					{
						return _decimalCount;
					}

					void FieldDescriptor::DecimalCount::set(int value)
					{
						_decimalCount = value;
					}

					System::Type ^FieldDescriptor::Type::get()
					{
						System::Type ^type;
						switch (_type)
						{
							case 'L': // logical data type, one character (T,t,F,f,Y,y,N,n)
								type = bool::typeid;
								break;
							case 'C': // char or string
								type = String::typeid;
								break;
							case 'D': // date
								type = DateTime::typeid;
								break;
							case 'N': // numeric
								type = double::typeid;
								break;
							case 'F': // double
								type = float::typeid;
								break;
							case 'B': // BLOB - not a dbase but this will hold the WKB for a geometry object.
								type = array<Byte>::typeid;
									break;
							default:
								throw gcnew NotSupportedException("Do not know how to parse Field type " + _type);
						}
						return type;
					}
				}
			}
		}
	}
}
