#include "DataTableStatisticsEM.h"
#include "BoxStatistics.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Data;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		BoxStatistics ^DataTableStatisticsEM::GetBoxStatistics(DataTable ^self, String ^fieldName)
		{
			DataColumn ^dc = self->Columns[fieldName];
			ArrayList ^lst = gcnew ArrayList();
			for each (DataRow ^row in self->Rows)
			{
				lst->Add(row[fieldName]);
			}
			lst->Sort();
			BoxStatistics ^result = gcnew BoxStatistics();
			if (lst->Count % 2 == 0)
			{
				if (dc->DataType == String::typeid)
				{

				}
				// For an even number of items, the mean is the average of the middle two values (after sorting)
				double high = Convert::ToDouble(lst->Count / 2);
				double low = Convert::ToDouble(lst->Count / 2 - 1);
				result->Median = (high + low) / 2;
			}
			else
			{
				result->Median = lst[safe_cast<int>(Math::Floor(lst->Count / safe_cast<double>(2)))];
			}
			return result;


		}
	}
}
