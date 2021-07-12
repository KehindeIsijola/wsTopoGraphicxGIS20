#if !defined(TPSYMBOL__INCLUDED_)
#define TPSYMBOL__INCLUDED_
enum UNITS{ METRIC, FOOT, ANG_DMS, ANG_RADIAN, ANG_GRAD, ANG_DD, NONE};
enum LAYERTYPES {
	layer_none,
	layer_border,
	layer_vector,// distance and bearing
	layer_bline,
	layer_connection,
	layer_title_text,// texts of titles
	layer_signature,// surveyors signture
	layer_planNo,// plan number, dates, etc
	layer_external_details,// details 
	layer_grid_lines,// gridlines
	layer_beaconId,
	layer_coordinates,
	layer_area,
	layer_areaListing,
	layer_plot_Ids,
	layer_PointMarker,
	layer_orientaion,
	layer_Scaletext,
	layer_Scalegraphics,
	layer_OItemsLayer,
	layer_ToBeImplemented1,
	layer_ToBeImplemented2,
	layer_ToBeImplemented3,
	layer_ToBeImplemented4,
	layer_ToBeImplemented5,
	layer_ToBeImplemented6,
	layer_ToBeImplemented7,
	layer_ToBeImplemented8,
	layer_ToBeImplemented9,
};
enum ANGULARTYPES {ang_dms,// degree minutes second
					ang_dm,
					ang_d,
					ang_dmrup,// degree minutes with seconds roundup
					ang_drup,// degree with minute and second roundup
					ang_dd,// decimal degree
					ang_radian,// radian
					ang_grad,// grad
					ang_secs,
					ang_mins,
					ang_none
							};
enum DATAENTRYMODE {normal, predictive}; // angular type
enum ADJUSTMENTTYPE {BOWDITCH, TRANSIT}; // adjustment type
enum ANGULARMODE {ANGLE_DMS, ANGLE_DEGREE, ANGLE_RADIAN, ANGLE_GRAD}; // angular type
enum ASTROTYPES {sunalmanac, sunro, sunastrofix, staralmanac, starro, positioning, identification};
enum LEVELTYPES {riseandfall, collimation};
enum LISTTYPES {traversing= 0, 
				listing, 
				alignment, 
				parcelation, 
				plottingpage, 
				tachyometry, 
				trilateration, 
				beaconextracts, 
				registerlisting, 
				utmntmgeo, 
				grid, 
				pointandangle, 
				datumtransformation, 
				sdtfcorrection, 
				none
				};
enum FEESTYPES {dfc, consultancy, components, summary, mmrates};
enum TRANSTYPES {_utmntmgeo, _grid, _gridangle, _datumtransformation};
enum NUMTYPES {arabic, roman, Cletter, Sletter};
enum ACADOBJ {acad_point, acad_line, acad_Cirle, acad_rectangle};
enum PENTYPES {PT_CONNECTION, PT_BEARING, PT_DISTANCE, PT_TITLE, PT_AREA, PT_GSCALE, PT_LSCALE, PT_DIRECTIONSYMBOL, PT_MUNICIPALITY, 
				PT_BUILDING, PT_BUILDINGLINE, PT_COUNTYBOUNDARY, PT_LGABOUNDARY, PT_STATEBOUNDARY, PT_INTERNATIONALBOUNDARY, 
				PT_METROPOLITANBOUNDARY };
// point markers types
enum POINTMARKERTYPE {MT_DOT, MT_CIRCLE, MT_FILLED_CIRCLE, MT_SQUARE, MT_FILLED_SQUARE, MT_CROSS, 
MT_TRIANGLE, MT_FILLED_TRIANGLE, MT_CONE, MT_FILLED_CONE, MT_ARROW}; 
// conversion constants
enum GeometryDrawingType {
	DrawPoint = 0,
	DrawLine = 1,
	DrawCircle = 2,
	DrawPolyline = 3,
	DrawPolygon = 4,
	DrawWidePolygon = 5,
	DrawWideCircle = 6,
	DrawEllipse = 7,
	DrawRectangle = 8
};
const double PI						=	3.1415926535897932384626433832795;
const double E						=	2.7182818285;
const double EarthRadius			=	6378249.145;
const double gravity				=	9.807;
const double SteelExpansionCoefficient = 0.0000112;
// linear
const double MILE_TO_METERS			=	1609.34;
const double KILOMETER_TO_MILES		=	0.62137119;
const double MILE_TO_KILOMETERS		=	1.609344;
const double METER_TO_FEET			=	3.2808399;
const double METER_TO_INCHES		=	39.370079;
const double MILLIMETERS_TO_INCH	=	1.0 / 25.4;
const double MILLIMETER_TO_INCHES	=	1.0 / 25.4; 
const double FEET_TO_METER			=	1.0 / 3.2808399;
const double FOOT_TO_METERS			=	0.3048;
const double FATHOM_TO_FEET			=	6.0;
const double FATHOM_TO_METERS		=	1.8288;
const double FURLONG_TO_KILOMETER	=	0.201168;
const double INCH_TO_MILLIMETERS	=	25.4;
const double INCH_TO_METERS			=	1.0 / 39.370079;
const double INCH_TO_CENTIMETERS	=	2.54;
const double NAUTICAL_MILE_TO_FEET	=	6076.1155;
const double NAUTICAL_MILE_TO_INCHES	=	72913.32;
const double NAUTICAL_MILE_TO_YARDS	=	2025.37;
const double NAUTICAL_MILE_TO_METERS	=	1853.18;
const double CHAIN_TO_METER			=	20.1168;
const double YARD_TO_METERS			=	0.9144;
const double LINK_TO_METERS			=	0.201168;	
// area
const double HECTARE_TO_ACRES		=	2.4710538;
const double ACRE_TO_HECTARES		=	0.40468564;
const double ACRE_TO_SQMETER		=	4046.86;
const double SQMILE_TO_ACRES		=	640.0;
const double SQKILOMETER_TO_HECTARES =	100.0;
const double SQMILE_TO_SQMETERS		=	2589990.0;
const double SQMILE_TO_SQKILOMETERS	=	2.58999;
const double SQINCH_TO_SQCENTIMETERS	=	6.4516;
const double SQINCH_TO_SQMETERS		=	0.00064516;
const double SQYARD_TO_SQMETER		=	0.836127;
const double SQFOOT_TO_SQMETER		=	0.092903;
const double SQCHAIN_TO_SQMETER		=	404.686;
const double ROOD_TO_SQMETER		=	1011.71;
const double SQKILOMETER_TO_ACRES	=	247.105;
// volume
const double CUBICYARD_TO_METERCUBE =	0.764555;
const double CUBICFOOT_TO_METERCUBE =	0.0283160;
const double CUBICINCH_TO_CMCUBE	=	16.3871;
const double GALLION_TO_METERCUBE	=	0.00454609;	 
const double GALLION_TO_LITRE		=	4.54609;	 
const double CUBICINCH_TO_LITRE		=	0.016387064;	 
const double LIQUIDPT_TO_LITRE		=	0.56826125;	 
const double LIQUIDOZ_TO_LITRE		=	0.02957353;	 
const double FLUIDOZ_TO_LITRE		=	0.028413063;	 
const double BARREL_TO_LITRE		=	163.65924;	 
// angular
const double RADIAN_TO_GRAD			=	(200.0 / PI);
const double GRAD_TO_RADIAN			=	(PI / 200.0);
const double GRAD_TO_DEGREE			=	0.9;
const double DEGREE_TO_GRAD			=	1.1111111111;
const double RADIAN_TO_DEGREE		=	(180.0 / PI);
const double DEGREE_TO_RADIAN		=	(PI / 180.0);
const double RADIAN_TO_SECONDS		=	206264.8062;
const double SECOND_TO_RADIAN       =   (1.0 / 206264.8062);
const double RADIAN_TO_MINUTES      =	(180.0 / PI * 60.0);
const double MINUTE_TO_RADIAN		=   (PI / 180.0 / 60.0);
const int MAX_PENNAME				=	30;
const int NOSTAR					=	1535;
const float STAR_EPOCH				=	1950.0;
const int HEADERITEMS				=	29;

#define UPDATECONTROL	 0;
#define UPDATEDATA       1;
#define dp( n ) "#n\0"

const unsigned vbBlack = 0x00;// Black 
const unsigned vbRed = 0xFF;// Red 
const unsigned vbGreen = 0xFF00;// Green 
const unsigned vbYellow = 0xFFFF;// Yellow 
const unsigned vbBlue = 0xFF0000;// Blue 
const unsigned vbMagenta = 0xFF00FF;// Magenta 
const unsigned vbCyan = 0xFFFF00;// Cyan 
const unsigned vbWhite = 0xFFFFFF;// White 

#endif // !TPSYMBOL__INCLUDED_

