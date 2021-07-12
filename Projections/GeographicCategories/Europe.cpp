using namespace System;

#include "Europe.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			Europe::Europe()
			{
				Albanian1987 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				ATFParis = gcnew ProjectionInfo("+proj=longlat +a=6376523 +b=6355862.933255573 +pm=2.337229166666667 +no_defs ");
				Belge1950Brussels = gcnew ProjectionInfo("+proj=longlat +ellps=intl +pm=4.367975 +no_defs ");
				Belge1972 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Bern1898 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Bern1898Bern = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +pm=7.439583333333333 +no_defs ");
				Bern1938 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				CH1903 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Datum73 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				DatumLisboaBessel = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				DatumLisboaHayford = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				DealulPiscului1933Romania = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				DealulPiscului1970Romania = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				DeutscheHauptdreiecksnetz = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				DutchRD = gcnew ProjectionInfo("+proj=sterea +lat_0=52.15616055999986 +lon_0=5.387638888999871 +k=0.999908 +x_0=155000 +y_0=463000 +ellps=bessel +units=m +no_defs");
				DutchRD = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Estonia1937 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Estonia1992 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				Estonia1997 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ETRF1989 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				ETRS1989 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				EUREFFIN = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				European1979 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				EuropeanDatum1950 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				EuropeanDatum1987 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Greek = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				GreekAthens = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +pm=23.7163375 +no_defs ");
				GreekGeodeticRefSystem1987 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				Hermannskogel = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Hjorsey1955 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				HungarianDatum1972 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS67 +no_defs ");
				IRENET95 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ISN1993 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				Kartastokoordinaattijarjestelma = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Lisbon = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				LisbonLisbon = gcnew ProjectionInfo("+proj=longlat +ellps=intl +pm=-9.131906111111112 +no_defs ");
				Lisbon1890 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Lisbon1890Lisbon = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +pm=-9.131906111111112 +no_defs ");
				LKS1992 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				LKS1994 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				Luxembourg1930 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Madrid1870Madrid = gcnew ProjectionInfo("+proj=longlat +a=6378298.3 +b=6356657.142669561 +pm=-3.687938888888889 +no_defs ");
				MGIFerro = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +pm=-17.66666666666667 +no_defs ");
				MilitarGeographischeInstitut = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				MonteMario = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				MonteMarioRome = gcnew ProjectionInfo("+proj=longlat +ellps=intl +pm=12.45233333333333 +no_defs ");
				NGO1948 = gcnew ProjectionInfo("+proj=longlat +a=6377492.018 +b=6356173.508712696 +no_defs ");
				NGO1948Oslo = gcnew ProjectionInfo("+proj=longlat +a=6377492.018 +b=6356173.508712696 +pm=10.72291666666667 +no_defs ");
				NorddeGuerreParis = gcnew ProjectionInfo("+proj=longlat +a=6376523 +b=6355862.933255573 +pm=2.337229166666667 +no_defs ");
				NouvelleTriangulationFrancaise = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				NTFParis = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +pm=2.337229166666667 +no_defs ");
				OSSN1980 = gcnew ProjectionInfo("+proj=longlat +ellps=airy +no_defs ");
				OSGB1936 = gcnew ProjectionInfo("+proj=longlat +ellps=airy +no_defs ");
				OSGB1970SN = gcnew ProjectionInfo("+proj=longlat +ellps=airy +no_defs ");
				OSNI1952 = gcnew ProjectionInfo("+proj=longlat +ellps=airy +no_defs ");
				Pulkovo1942 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				Pulkovo1942Adj1958 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				Pulkovo1942Adj1983 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				Pulkovo1995 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				Qornoq = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ReseauNationalBelge1950 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ReseauNationalBelge1972 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Reykjavik1900 = gcnew ProjectionInfo("+proj=longlat +a=6377019.27 +b=6355762.5391 +no_defs ");
				RGF1993 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				Roma1940 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				RT1990 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				RT38 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				RT38Stockholm = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +pm=18.05827777777778 +no_defs ");
				S42Hungary = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				SJTSK = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				SWEREF99 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				SwissTRF1995 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				TM65 = gcnew ProjectionInfo("+proj=longlat +a=6377340.189 +b=6356034.447938534 +no_defs ");
				TM75 = gcnew ProjectionInfo("+proj=longlat +a=6377340.189 +b=6356034.447938534 +no_defs ");


			}
		}
	}
}
