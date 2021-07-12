using namespace System;

#include "NadTables.h"
#include "NadTable.h"

using namespace System::Collections::Generic;
using namespace System::IO;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		NadTables::NadTables()
		{
			_tables = gcnew Dictionary<String^, NadTable^>();
			Assembly ^a = Assembly::GetExecutingAssembly();
			array<String^> ^names = a->GetManifestResourceNames();

			for each (String ^s in names)
			{

				if (s->EndsWith(".lla"))
				{
					Stream ^text = a->GetManifestResourceStream(s);
					NadTable ^nt = gcnew NadTable(text);
					if (_tables->ContainsKey(nt->Name))
					{
						continue;
					}
					_tables->Add(nt->Name, nt);
				}
			}

		}

		Dictionary<String^, NadTable^> ^NadTables::Tables::get()
		{
			return _tables;
		}
	}
}
