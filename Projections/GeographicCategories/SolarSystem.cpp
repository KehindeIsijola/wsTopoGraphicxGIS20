using namespace System;

#include "SolarSystem.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			SolarSystem::SolarSystem()
			{
				Adrastea2000 = gcnew ProjectionInfo("+proj=longlat +a=8200 +b=8200 +no_defs ");
				Amalthea2000 = gcnew ProjectionInfo("+proj=longlat +a=83500 +b=83500 +no_defs ");
				Ananke2000 = gcnew ProjectionInfo("+proj=longlat +a=10000 +b=10000 +no_defs ");
				Ariel2000 = gcnew ProjectionInfo("+proj=longlat +a=578900 +b=578900 +no_defs ");
				Atlas2000 = gcnew ProjectionInfo("+proj=longlat +a=16000 +b=16000 +no_defs ");
				Belinda2000 = gcnew ProjectionInfo("+proj=longlat +a=33000 +b=33000 +no_defs ");
				Bianca2000 = gcnew ProjectionInfo("+proj=longlat +a=21000 +b=21000 +no_defs ");
				Callisto2000 = gcnew ProjectionInfo("+proj=longlat +a=2409300 +b=2409300 +no_defs ");
				Calypso2000 = gcnew ProjectionInfo("+proj=longlat +a=9500 +b=9500 +no_defs ");
				Carme2000 = gcnew ProjectionInfo("+proj=longlat +a=15000 +b=15000 +no_defs ");
				Charon2000 = gcnew ProjectionInfo("+proj=longlat +a=593000 +b=593000 +no_defs ");
				Cordelia2000 = gcnew ProjectionInfo("+proj=longlat +a=13000 +b=13000 +no_defs ");
				Cressida2000 = gcnew ProjectionInfo("+proj=longlat +a=31000 +b=31000 +no_defs ");
				Deimos2000 = gcnew ProjectionInfo("+proj=longlat +a=6200 +b=6200 +no_defs ");
				Desdemona2000 = gcnew ProjectionInfo("+proj=longlat +a=27000 +b=27000 +no_defs ");
				Despina2000 = gcnew ProjectionInfo("+proj=longlat +a=74000 +b=74000 +no_defs ");
				Dione2000 = gcnew ProjectionInfo("+proj=longlat +a=560000 +b=560000 +no_defs ");
				Elara2000 = gcnew ProjectionInfo("+proj=longlat +a=40000 +b=40000 +no_defs ");
				Enceladus2000 = gcnew ProjectionInfo("+proj=longlat +a=249400 +b=249400 +no_defs ");
				Epimetheus2000 = gcnew ProjectionInfo("+proj=longlat +a=59500 +b=59500 +no_defs ");
				Europa2000 = gcnew ProjectionInfo("+proj=longlat +a=1562090 +b=1562090 +no_defs ");
				Galatea2000 = gcnew ProjectionInfo("+proj=longlat +a=79000 +b=79000 +no_defs ");
				Ganymede2000 = gcnew ProjectionInfo("+proj=longlat +a=2632345 +b=2632345 +no_defs ");
				Helene2000 = gcnew ProjectionInfo("+proj=longlat +a=17500 +b=700.0000000000046 +no_defs ");
				Himalia2000 = gcnew ProjectionInfo("+proj=longlat +a=85000 +b=85000 +no_defs ");
				Hyperion2000 = gcnew ProjectionInfo("+proj=longlat +a=133000 +b=133000 +no_defs ");
				Iapetus2000 = gcnew ProjectionInfo("+proj=longlat +a=718000 +b=718000 +no_defs ");
				Io2000 = gcnew ProjectionInfo("+proj=longlat +a=1821460 +b=1821460 +no_defs ");
				Janus2000 = gcnew ProjectionInfo("+proj=longlat +a=888000 +b=888000 +no_defs ");
				Juliet2000 = gcnew ProjectionInfo("+proj=longlat +a=42000 +b=42000 +no_defs ");
				Jupiter2000 = gcnew ProjectionInfo("+proj=longlat +a=71492000 +b=66853999.99999999 +no_defs ");
				Larissa2000 = gcnew ProjectionInfo("+proj=longlat +a=104000 +b=89000 +no_defs ");
				Leda2000 = gcnew ProjectionInfo("+proj=longlat +a=5000 +b=5000 +no_defs ");
				Lysithea2000 = gcnew ProjectionInfo("+proj=longlat +a=12000 +b=12000 +no_defs ");
				Mars1979 = gcnew ProjectionInfo("+proj=longlat +a=3393400 +b=3375730 +no_defs ");
				Mars2000 = gcnew ProjectionInfo("+proj=longlat +a=3396190 +b=3376200 +no_defs ");
				Mercury2000 = gcnew ProjectionInfo("+proj=longlat +a=2439700 +b=2439700 +no_defs ");
				Metis2000 = gcnew ProjectionInfo("+proj=longlat +a=30000 +b=20000 +no_defs ");
				Mimas2000 = gcnew ProjectionInfo("+proj=longlat +a=1986300 +b=1986300 +no_defs ");
				Miranda2000 = gcnew ProjectionInfo("+proj=longlat +a=235800 +b=235800 +no_defs ");
				Moon2000 = gcnew ProjectionInfo("+proj=longlat +a=1737400 +b=1737400 +no_defs ");
				Naiad2000 = gcnew ProjectionInfo("+proj=longlat +a=29000 +b=29000 +no_defs ");
				Neptune2000 = gcnew ProjectionInfo("+proj=longlat +a=24764000 +b=24341000 +no_defs ");
				Nereid2000 = gcnew ProjectionInfo("+proj=longlat +a=170000 +b=170000 +no_defs ");
				Oberon2000 = gcnew ProjectionInfo("+proj=longlat +a=761400 +b=761400 +no_defs ");
				Ophelia2000 = gcnew ProjectionInfo("+proj=longlat +a=15000 +b=15000 +no_defs ");
				Pan2000 = gcnew ProjectionInfo("+proj=longlat +a=10000 +b=10000 +no_defs ");
				Pandora2000 = gcnew ProjectionInfo("+proj=longlat +a=41900 +b=41900 +no_defs ");
				Pasiphae2000 = gcnew ProjectionInfo("+proj=longlat +a=18000 +b=18000 +no_defs ");
				Phobos2000 = gcnew ProjectionInfo("+proj=longlat +a=11100 +b=11100 +no_defs ");
				Phoebe2000 = gcnew ProjectionInfo("+proj=longlat +a=110000 +b=110000 +no_defs ");
				Pluto2000 = gcnew ProjectionInfo("+proj=longlat +a=1195000 +b=1195000 +no_defs ");
				Portia2000 = gcnew ProjectionInfo("+proj=longlat +a=54000 +b=54000 +no_defs ");
				Prometheus2000 = gcnew ProjectionInfo("+proj=longlat +a=50100 +b=50100 +no_defs ");
				Proteus2000 = gcnew ProjectionInfo("+proj=longlat +a=208000 +b=208000 +no_defs ");
				Puck2000 = gcnew ProjectionInfo("+proj=longlat +a=77000 +b=77000 +no_defs ");
				Rhea2000 = gcnew ProjectionInfo("+proj=longlat +a=764000 +b=764000 +no_defs ");
				Rosalind2000 = gcnew ProjectionInfo("+proj=longlat +a=27000 +b=27000 +no_defs ");
				Saturn2000 = gcnew ProjectionInfo("+proj=longlat +a=60268000 +b=54364000 +no_defs ");
				Sinope2000 = gcnew ProjectionInfo("+proj=longlat +a=14000 +b=14000 +no_defs ");
				Telesto2000 = gcnew ProjectionInfo("+proj=longlat +a=11000 +b=11000 +no_defs ");
				Tethys2000 = gcnew ProjectionInfo("+proj=longlat +a=529800 +b=529800 +no_defs ");
				Thalassa2000 = gcnew ProjectionInfo("+proj=longlat +a=40000 +b=40000 +no_defs ");
				Thebe2000 = gcnew ProjectionInfo("+proj=longlat +a=49300 +b=49300 +no_defs ");
				Titan2000 = gcnew ProjectionInfo("+proj=longlat +a=2575000 +b=2575000 +no_defs ");
				Titania2000 = gcnew ProjectionInfo("+proj=longlat +a=788900 +b=788900 +no_defs ");
				Triton2000 = gcnew ProjectionInfo("+proj=longlat +a=1352600 +b=1352600 +no_defs ");
				Umbriel2000 = gcnew ProjectionInfo("+proj=longlat +a=584700 +b=584700 +no_defs ");
				Uranus2000 = gcnew ProjectionInfo("+proj=longlat +a=25559000 +b=24973000 +no_defs ");
				Venus1985 = gcnew ProjectionInfo("+proj=longlat +a=6051000 +b=6051000 +no_defs ");
				Venus2000 = gcnew ProjectionInfo("+proj=longlat +a=6051800 +b=6051800 +no_defs ");

			}
		}
	}
}
