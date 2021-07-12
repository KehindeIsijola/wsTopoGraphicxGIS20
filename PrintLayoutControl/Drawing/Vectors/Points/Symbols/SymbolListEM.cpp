#include "SymbolListEM.h"
#include "../../../Size2D.h"
#include "ISymbol.h"

using namespace System;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Size2D ^SymbolListEM::GetBoundingSize(IList<ISymbol^> ^self)
		{
			Size2D ^size = gcnew Size2D();

			for each (ISymbol ^symbol in self)
			{
				Size2D ^bsize = symbol->GetBoundingSize();
				size->Width = Math::Max(size->Width, bsize->Width);
				size->Height = Math::Max(size->Width, bsize->Height);
			}
			return size;
		}
	}
}
