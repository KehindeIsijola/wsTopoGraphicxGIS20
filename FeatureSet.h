#pragma once
#include "InterfaceClass.h"
using namespace MapWinGIS;
using namespace System;

public interface class IFeatureSet : ILayerSource
{
	property FeatureCollection^ Features;
		property IGeometryStyle^ Style;
		property FeatureCategoryList Categories;
		property GeometryType GeometryType;
		property ZValueType ZValueType;
		property FeatureSourceType SourceType;
		property FeatureSetSpatialIndex SpatialIndex;
		property AttributeTable Table;
		property ILabelsLayer Labels;
		property DiagramsLayer Diagrams;
		property AttributeFieldList Fields;
	IGeometry^ GetGeometry(int index);

	IFeatureSet^ Clone(GeometryType newType, ZValueType zValue = ZValueType::None);
	IFeatureSet^ Clone();
	bool Dump(System::String^ shapefileName);
	bool LoadDataFrom(System::String^ shapefileName);
	bool Save();
	bool SaveAs(System::String^ shapefileName);
	bool SaveAsEx(System::String^ filename, bool stopEditMode, bool unboundFile = false);
	property bool PointOrMultiPoint;
	property bool IsPolyline;
	property bool IsPolygon;

	property int NumSelected;
	void SelectAll();
	void ClearSelection();
	void InvertSelection();
	bool SelectByShapefile(IFeatureSet^ sf, SpatialRelation relation, bool selectedOnly, /*out int[]*/ int *result);
	IEnumerable<IFeature>^ SelectShapes(IEnvelope^ boundBox, double tolerance = 0, MapSelectionMode selectionMode = MapSelectionMode::Intersection);

	property CollisionMode CollisionMode;
	property bool Snappable;
	property bool Volatile;
	property bool Identifiable;
	property System::String^ VisibilityExpression;
	property Color SelectionColor;
	property byte SelectionTransparency;

	property bool EditingShapes;
	property bool EditingTable;
	property bool InteractiveEditing;
	bool StartEditingShapes(bool startEditTable = true);
	bool StartEditingTable();
	bool StopEditingShapes(bool applyChanges = true, bool stopEditTable = true);
	bool StopEditingTable(bool applyChanges = true);

	IFeatureSet^ Difference(bool selectedOnlySubject, IFeatureSet^ sfOverlay, bool selectedOnlyOverlay);
	IFeatureSet^ Dissolve(int fieldIndex, bool selectedOnly);
	IFeatureSet^ AggregateShapes(bool selectedOnly, int fieldIndex = -1);
	IFeatureSet^ AggregateShapesWithStats(bool selectedOnly, int fieldIndex = -1, FieldOperationList statOperations = nullptr);
	IFeatureSet^ BufferByDistance(double distance, int nSegments, bool selectedOnly, bool mergeResults);
	IFeatureSet^ Clip(bool selectedOnlySubject, IFeatureSet^ sfOverlay, bool selectedOnlyOverlay);
	IFeatureSet^ DissolveWithStats(int fieldIndex, bool selectedOnly, FieldOperationList statOperations = nullptr);
	IFeatureSet^ ExplodeShapes(bool selectedOnly);
	IFeatureSet^ ExportSelection();
	IFeatureSet^ Segmentize();
	IFeatureSet^ SimplifyLines(double tolerance, bool selectedOnly);
	IFeatureSet^ Sort(int fieldIndex, bool ascending);
	IFeatureSet^ SymmDifference(bool selectedOnlySubject, IFeatureSet^ sfOverlay, bool selectedOnlyOverlay);
	IFeatureSet^ Union(bool selectedOnlySubject, IFeatureSet^ sfOverlay, bool selectedOnlyOverlay);
	IFeatureSet^ Merge(bool selectedOnlyThis, IFeatureSet^ sf, bool selectedOnly);
	IFeatureSet^ Intersection(bool selectedOnlyOfThis, IFeatureSet^ sf, bool selectedOnly, GeometryType geometryType);
	IFeatureSet^ Reproject(ISpatialReference^ newProjection, /*out */int reprojectedCount);
	IFeatureSet^ FixUpShapes(bool selectedOnly);

	bool Move(double xOffset, double yOffset);
	bool GetClosestVertex(double x, double y, double maxDistance, /*out*/ int shapeIndex, /*out*/ int pointIndex, /*out*/ double distance);
	bool ReprojectInPlace(ISpatialReference^ newProjection, /*ref*/ int *reprojectedCount);
	bool GetRelatedShapes(int referenceIndex, SpatialRelation^ relation, /*ref int[]*/int *resultArray);
	bool GetRelatedShapes(IGeometry^ referenceShape, SpatialRelation^ relation, /*ref int[]*/ int *resultArray);

	property GeometryValidationInfo LastInputValidation;
	property GeometryValidationInfo LastOutputValidation;
	bool HasInvalidShapes();
	void Deserialize(bool loadSelection, System::String^ state);
	System::String^ Serialize(bool saveSelection);
	System::String^ Serialize(bool saveSelection, bool serializeCategories);
	property IStopExecutionCallback StopExecution;

		// TODO: better to have it in labels class (make changes in ocx); 
	int GenerateEmptyLabels(LabelPosition method, bool largestPartOnly = false);

	property IList<int> SelectedIndices;

	bool FeatureSelected(int shapeIndex);
	void FeatureSelected(int shapeIndex, bool value);

	property int NumFeatures;

	property int MinDrawingSize;

	property System::String^ SortField;
	property bool SortAscending;
	void UpdateSortField();

	bool StartAppendMode();
	void StopAppendMode();
	property bool AppendMode;

	int GenerateLabels(int fieldIndex, LabelPosition position, bool largestPartOnly = false);

	#pragma region Not implemented

		//int get_numPoints(int ShapeIndex);

		//tkGeometryEngine GeometryEngine { get; set; }
		//tkSelectionAppearance SelectionAppearance { get; set; }
		//ShapeDrawingOptions SelectionDrawingOptions { get; set; }
		// bool Resource(string newShpPath);

		#pragma endregion
}
