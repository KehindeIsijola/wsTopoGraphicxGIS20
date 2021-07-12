#pragma once


class CProjectionTreeView :	public CTreeView
{
};

class Territory //: ITerritory
{
	/// <summary>
	/// The code of territory (coordinate system , country or region)
	/// </summary>
public:
	__declspec(property(get = getCode, put = putCode)) int Code;
//	int Code{ get; set; }

		/// <summary>
		/// The name of territory
		/// </summary>
	__declspec(property(get = getName, put = putName)) CString Name;
//	CString Name{ get; set; }

		/// <summary>
		/// The left bound
		/// </summary>
	__declspec(property(get = getLeft, put = putLeft)) double Left;
//	double Left{ get; set; }

		/// <summary>
		/// The right bound
		/// </summary>
	__declspec(property(get = getRight, put = putRight)) double Right;
//	double Right{ get; set; }

		/// <summary>
		/// The top bound
		/// </summary>
	__declspec(property(get = getTop, put = putTop)) double Top;
//	double Top{ get; set; }

		/// <summary>
		/// The bottom bound
		/// </summary>
	__declspec(property(get = getBottom, put = putBottom)) double Bottom;
//	double Bottom{ get; set; }

	__declspec(property(get = getIsActive, put = putIsActive)) bool IsActive;
//	bool IsActive{ get; set; }   // fall within bounds

	/// <summary>
	/// Settings name as string representation
	/// </summary>
	__declspec(property(get = getIsActive, put = putIsActive)) bool IsActive;

	/*override*/ CString ToString();
};

class CoordinateSystem : Territory//, ICoordinateSystem
{
	public:
	/// <summary>
	/// A string describing the scope from EPSG database, typically names of countries
	/// </summary>
	__declspec(property(get = getScope, put = putScope)) CString Scope;
//	public string Scope{ get; set; }

		/// <summary>
		/// Text description of the area coordinate system applies to
		/// </summary>
	__declspec(property(get = getAreaName, put = putAreaName)) CString AreaName;
//	public string AreaName{ get; set; }

		/// <summary>
		/// Remarks on coordinate system
		/// </summary>
	__declspec(property(get = getRemarks, put = putRemarks)) CString Remarks;
//	public string Remarks{ get; set; }

		/// <summary>
		/// Settings name as string representation
		/// </summary>
	CString ToString();

	/// <summary>
	/// Proj4 string for the coordinate system
	/// </summary>
		__declspec(property(get = getProj4, put = putProj4)) CString Proj4;
	//	public string Proj4{ get; set; }

		/// <summary>
		/// List of alternative proj4 formulations of the given projection
		/// </summary>
		__declspec(property(get = getDialects, put = putDialects)) List<CString> Dialects;
	//	public List<string> Dialects{ get; set; }

		/// <summary>
		/// Creates a new instance of the CoordinateSystem class
		/// </summary>
		CoordinateSystem();

	/// <summary>
	/// Gets the extents where coordinate system is applicable (decimal degrees)
	/// </summary>
		__declspec(property(get = getExtents/*, put = putExtents*/)) IEnvelope Extents;


		bool Filter(CString token);

		/// <summary>
		/// Gets or sets ESRI name of the projected obtained by using SpatialReference.ExportToEsri.
		/// </summary>
		__declspec(property(get = getEsriName, put = putEsriName)) CString EsriName;
	//	public string EsriName{ get; set; }
};

interface ISimpleComWrapper
{
	__declspec(property(get = getInternalObject)) object InternalObject;
};

interface IComWrapper : ISimpleComWrapper
{
	__declspec(property(get = getLastError)) CString LastError;
	__declspec(property(get = getTag)) CString Tag;
};

interface ISerializableComWrapper : IComWrapper
{
	CString Serialize();
	bool Deserialize(CString state);
};

interface IEnvelope : IComWrapper
{
	ICoordinate Center{ get; }

	double Height{ get; }

	double MaxM{ get; }

	double MaxX{ get; }

	double MaxY{ get; }

	double MaxZ{ get; }

	double MinM{ get; }

	double MinX{ get; }

	double MinY{ get; }

	double MinZ{ get; }

	double Width{ get; }

	IEnvelope Adjust(double xyRatio);

	bool EqualsTo(IEnvelope env, double threshold = 0d);

	IEnvelope Inflate(double dx, double dy);

	IEnvelope Move(double dx, double dy);

	bool PointWithin(double x, double y);

	void SetBounds(double xMin, double xMax, double yMin, double yMax);

	void SetBounds(ICoordinate center, double width, double height);

	IGeometry ToGeometry();

	Rectangle ToRectangle();

	void Union(IEnvelope env);

	void MoveCenterTo(double xCenter, double yCenter);

	IEnvelope Clone();
};

interface ICoordinate : IComWrapper
{
	__declspec(property(get = getM)) double M;
	__declspec(property(get = getX)) double X;
	__declspec(property(get = getY)) double Y;
	__declspec(property(get = getY)) double Y;


	ICoordinate Clone();
};

ref class CProjectionTreeView :
	public CTreeView
{
};
