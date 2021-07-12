#include "CustomSymbolizerCollectionEM.h"
#include "CustomLineSymbolizer.h"
#include "CustomPointSymbolizer.h"
#include "CustomPolygonSymbolizer.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::IO;
using namespace System::Runtime::Serialization;
using namespace System::Runtime::Serialization::Formatters::Binary;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		void CustomSymbolizerCollectionEM::Save(IEnumerable<CustomLineSymbolizer^> ^self, String ^fileName)
		{
			System::IO::Stream ^myStream = System::IO::File::Open(fileName, FileMode::Create);
			BinaryFormatter ^bformatter = gcnew BinaryFormatter();

			Console::WriteLine("Writing Symbolizers to file");
			bformatter->Serialize(myStream, self);
			myStream->Close();

		}

		void CustomSymbolizerCollectionEM::Save(IEnumerable<CustomPointSymbolizer^> ^self, String ^fileName)
		{

		}

		void CustomSymbolizerCollectionEM::Save(IEnumerable<CustomPolygonSymbolizer^> ^self, String ^fileName)
		{

		}

		void CustomSymbolizerCollectionEM::Load(IEnumerable<CustomLineSymbolizer^> ^self, String ^fileName)
		{
			self = nullptr;

			if (File::Exists(fileName))
			{
				System::IO::Stream ^myStream = System::IO::File::Open(fileName, FileMode::Open);
				BinaryFormatter ^bformatter = gcnew BinaryFormatter();

				Console::WriteLine("Reading Information");
				self = safe_cast<IEnumerable<CustomLineSymbolizer^>^>(bformatter->Deserialize(myStream));
				myStream->Close();
			}
		}
	}
}
