#include "Global.h"

using namespace System;
using namespace System::Data;
using namespace System::Data::OleDb;
using namespace System::Globalization;
using namespace System::IO;
using namespace System::Reflection;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{

				Global::Global()
				{
					nfi = gcnew NumberFormatInfo();
					nfi->NumberDecimalSeparator = ".";
				}

				NumberFormatInfo ^Global::GetNfi()
				{
					return global->nfi;
				}
			}
		}
	}
}
