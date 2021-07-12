#include "Country.h"

Country::Country()
{
	GeographicCs = gcnew List<IGeographicCs^>();
	ProjectedCs = gcnew List<int>();
}