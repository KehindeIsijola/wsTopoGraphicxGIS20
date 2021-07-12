using namespace System;

#include "SouthAmerica.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			SouthAmerica::SouthAmerica()
			{
				Aratu = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Bogota = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				BogotaBogota = gcnew ProjectionInfo("+proj=longlat +ellps=intl +pm=-74.08091666666667 +no_defs ");
				CampoInchauspe = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ChosMalal1914 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Chua = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				CorregoAlegre = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				GuyaneFrancaise = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				HitoXVIII1963 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				LaCanoa = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Lake = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				LomaQuintana = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				MountDillon = gcnew ProjectionInfo("+proj=longlat +a=6378293.639 +b=6356617.98149216 +no_defs ");
				Naparima1955 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Naparima1972 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				PampadelCastillo = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				POSGAR = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				POSGAR1998 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ProvisionalSouthAmer = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				REGVEN = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				SapperHill1943 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				SIRGAS = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				SouthAmericanDatum1969 = gcnew ProjectionInfo("+proj=longlat +ellps=aust_SA +no_defs ");
				Trinidad1903 = gcnew ProjectionInfo("+proj=longlat +a=6378293.639 +b=6356617.98149216 +no_defs ");
				Yacare = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Zanderij = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");

			}
		}
	}
}
