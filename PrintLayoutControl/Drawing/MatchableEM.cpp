using namespace System;

#include "MatchableEM.h"
#include "IMatchable.h"

using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		bool MatchableEM::Matches(IMatchable ^self, IMatchable ^other)
		{
			List<String^> ^ignoreMe;
			return self->Matches(other, ignoreMe);
		}
	}
}
