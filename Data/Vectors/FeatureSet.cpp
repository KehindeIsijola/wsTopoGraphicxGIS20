#include "FeatureSet.h"
#include "FeatureEventArgs.h"
#include "IFeatureList.h"
#include "ShapeRange.h"
#include "IFeature.h"
#include "FeatureList.h"
#include "Feature.h"
#include "../Field.h"
#include "PartRange.h"
#include "HoleRange.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Projections;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		FeatureSet::FeatureSet()
		{
			Configure();
		}

		FeatureSet::FeatureSet(FeatureTypes ^featureType) : FeatureSet()
		{
			_featureType = featureType;
		}

		FeatureSet::FeatureSet(IList<IFeature^> ^inFeatures)
		{

			_progressHandler = Components->DataManager.DefaultDataManager.ProgressHandler;
			_progressMeter = gcnew ProgressMeter(_progressHandler);
			_dataTable = gcnew DataTable();
			_dataTable->RowDeleted += gcnew System::Data::DataRowChangeEventHandler(this, &FeatureSet::DataTableRowDeleted);
			if (inFeatures->Count > 0)
			{
				FeatureType = inFeatures[0]->FeatureType;
			}
			_features = gcnew FeatureList(this);
			if (inFeatures->Count > 0)
			{
				if (inFeatures[0]->ParentFeatureSet != nullptr)
				{
					CopyTableSchema(inFeatures[0]->ParentFeatureSet);
				}
				else
				{
					if (inFeatures[0]->DataRow != nullptr)
					{
						CopyTableSchema(inFeatures[0]->DataRow.Table);
					}
				}
				_features->SuspendEvents();
				for each (IFeature ^f in inFeatures)
				{
					IFeature ^myFeature = f->Copy();
					_features->Add(myFeature);
				}
				_features->ResumeEvents();
			}
		}

		void FeatureSet::DataTableRowDeleted(Object ^sender, DataRowChangeEventArgs ^e)
		{
			Features->Remove(_featureLookup[e->Row]);
			_featureLookup->Remove(e->Row);
		}

		IFeature ^FeatureSet::AddFeature(IBasicGeometry ^geometry)
		{
			IFeature ^f = gcnew Feature(geometry, this);
			return f;
		}

		void FeatureSet::Configure()
		{
			_featureLookup = gcnew Dictionary<DataRow^, IFeature^>();
			_progressHandler = Components->DataManager.DefaultDataManager.ProgressHandler;
			_progressMeter = gcnew ProgressMeter(_progressHandler);
			_features = gcnew FeatureList(this);
			_features->FeatureAdded += FeaturesFeatureAdded;
			_features->FeatureRemoved += FeaturesFeatureRemoved;
			_dataTable = gcnew DataTable();
		}

		void FeatureSet::FeaturesFeatureRemoved(Object ^sender, FeatureEventArgs ^e)
		{
			_featureLookup->Remove(e->Feature->DataRow);
			FeatureRemoved(sender, e);
		}

		void FeatureSet::FeaturesFeatureAdded(Object ^sender, FeatureEventArgs ^e)
		{
			if (e->Feature->DataRow == nullptr)
			{
				return;
			}
			if (_featureLookup->ContainsKey(e->Feature->DataRow))
			{
				_featureLookup[e->Feature->DataRow] = e->Feature;
			}
			else
			{
				_featureLookup->Add(e->Feature->DataRow, e->Feature);
			}
			FeatureAdded(sender, e);
		}

		IFeature ^FeatureSet::FeatureFromRow(DataRow ^row)
		{
			return _featureLookup[row];
		}

		void FeatureSet::CopyFeatures(IFeatureSet ^source, bool copyAttributes)
		{

			for each (DataColumn ^dc in source->DataTable->Columns)
			{
				if (dc != nullptr)
				{
					DataColumn ^outCol = gcnew DataColumn(dc->ColumnName, dc->DataType, dc->Expression, dc->ColumnMapping);
					Field ^fld = gcnew Field(outCol);
					DataTable->Columns->Add(fld);
				}
			}
			Features->SuspendEvents();
			for each (IFeature ^f in source->Features)
			{
				IFeature ^copy = AddFeature(f->BasicGeometry);
				if (copyAttributes)
				{
					for (int col = 0; col < source->DataTable->Columns->Count; col++)
					{
						copy->DataRow[col] = f->DataRow[col];
					}
				}
			}
			Features->ResumeEvents();
		}

		void FeatureSet::CopyTableSchema(IFeatureSet ^source)
		{
			DataTable->Columns->Clear();
			DataTable ^dt = source->DataTable;
			for each (DataColumn ^dc in dt->Columns)
			{
				if (dc != nullptr)
				{
					DataColumn ^outCol = gcnew DataColumn(dc->ColumnName, dc->DataType, dc->Expression, dc->ColumnMapping);
					Field ^fld = gcnew Field(outCol);
					DataTable->Columns->Add(fld);
				}
			}
		}

		void FeatureSet::CopyTableSchema(DataTable ^sourceTable)
		{
			DataTable->Columns->Clear();
			for each (DataColumn ^dc in sourceTable->Columns)
			{
				if (dc != nullptr)
				{
					DataColumn ^outCol = gcnew DataColumn(dc->ColumnName, dc->DataType, dc->Expression, dc->ColumnMapping);
					Field ^fld = gcnew Field(outCol);
					DataTable->Columns->Add(fld);
				}
			}
		}

		FeatureSet ^FeatureSet::CopySubset(List<int> ^indices)
		{
			FeatureSet ^copy = dynamic_cast<FeatureSet^>(MemberwiseClone());
			if (copy == nullptr)
			{
				return nullptr;
			}
			copy->Features = gcnew FeatureList(copy);
			for each (int row in indices)
			{
				copy->Features->Add(Features[row]);
			}
			copy->InvalidateEnvelope(); // the new set will likely have a different envelope bounds
			return copy;

		}

		IFeatureSet ^FeatureSet::IFeatureSet_CopySubset(List<int> ^indices)
		{
			return CopySubset(indices);
		}

		FeatureSet ^FeatureSet::CopySubset(String ^filterExpression)
		{
			return CopySubset(Find(filterExpression));
		}

		IFeatureSet ^FeatureSet::IFeatureSet_CopySubset(String ^filterExpression)
		{
			return CopySubset(filterExpression);
		}

		List<int> ^FeatureSet::Find(String ^filterExpression)
		{
			List<int> ^result = gcnew List<int>();
			array<DataRow^> ^hits = _dataTable->Select(filterExpression);
			for each (DataRow ^dr in hits)
			{
				result->Add(_dataTable->Rows->IndexOf(dr));
			}
			return result;
		}

		void FeatureSet::Open()
		{
			InternalDataSet = Components->DataManager.DefaultDataManager.OpenVector();
		}

		void FeatureSet::Open(String ^filename)
		{
			InternalDataSet = Components->DataManager.DefaultDataManager.OpenVector(filename, true, _progressHandler);
		}

		IFeatureSet ^FeatureSet::OpenFile()
		{
			return Components->DataManager.DefaultDataManager.OpenVector();
		}

		IFeatureSet ^FeatureSet::OpenFile(String ^filename)
		{
			return dynamic_cast<IFeatureSet^>(Components->DataManager.DefaultDataManager.OpenFile(filename));
		}

		IFeatureSet ^FeatureSet::OpenFile(String ^filename, IProgressHandler ^progressHandler)
		{
			return dynamic_cast<IFeatureSet^>(Components->DataManager.DefaultDataManager.OpenFile(filename, true, progressHandler));

		}

		void FeatureSet::FillAttributes()
		{
			FillAttributes(_progressHandler);
		}

		void FeatureSet::FillAttributes(IProgressHandler ^progressHandler)
		{
			// Not supported at this level
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->FillAttributes();
			}
		}

		void FeatureSet::InvalidateEnvelope()
		{
			_envelope = nullptr;

		}

		void FeatureSet::InitializeVertices()
		{
			OnInitializeVertices();
		}

		void FeatureSet::InvalidateVertices()
		{
			_verticesAreValid = false;
			OnVerticesInvalidated();
		}

		void FeatureSet::Save()
		{
			SaveAs(Filename, true);
		}

		void FeatureSet::SaveAs(String ^filename, bool overwrite)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->SaveAs(filename, overwrite);
			}
			else
			{
				if (FeatureType == FeatureTypes::Unspecified)
				{
					if (Features->Count > 0)
					{
						FeatureType = Features[0].FeatureType;
					}
				}
				IFeatureSet ^result = Components->DataManager.DefaultDataManager.CreateVector(filename, FeatureType, ProgressHandler);
				result->CopyFeatures(this, true);
				result->Save();
			}
		}

		List<IFeature^> ^FeatureSet::Select(IEnvelope ^region)
		{
			IEnvelope ^ignoreMe;
			return Select(region, ignoreMe);
		}

		List<IFeature^> ^FeatureSet::Select(IEnvelope ^region, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedRegion)
		{
			affectedRegion = gcnew Envelope();
			List<IFeature^> ^result = gcnew List<IFeature^>();
			for each (IFeature ^feature in Features)
			{
				if (!feature->Envelope->Intersects(region))
				{
					continue;
				}
				result->Add(feature);
				affectedRegion->ExpandToInclude(feature->Envelope);
			}
			return result;

		}

		List<IFeature^> ^FeatureSet::SelectByAttribute(String ^filterExpression)
		{
			List<IFeature^> ^result = gcnew List<IFeature^>();
			DataTable ^dt = DataTable;
			bool isTemp = false;
			if (filterExpression != nullptr)
			{
				if (filterExpression->Contains("[FID]") && DataTable->Columns->Contains("FID") == false)
				{
					AddFid();
					isTemp = true;
				}
			}

			array<DataRow^> ^rows = dt->Select(filterExpression);
			if (FeatureLookup != nullptr)
			{
				for each (DataRow ^dr in rows)
				{
					result->Add(FeatureLookup[dr]);
				}

			}

			if (isTemp)
			{
				dt->Columns->Remove("FID");
			}
			return result;
		}

		void FeatureSet::AddFid()
		{
			DataTable ^dt = DataTable;
			if (dt->Columns->Contains("FID"))
			{
				return;
			}
			dt->Columns->Add("FID", int::typeid);
			for (int i = 0; i < dt->Rows->Count; i++)
			{
				dt->Rows[i]["FID"] = i;
			}
		}

		CoordinateTypes FeatureSet::CoordinateType::get()
		{
			return _coordinateType;
		}

		void FeatureSet::CoordinateType::set(CoordinateTypes value)
		{
			_coordinateType = value;

		}

		DataTable ^FeatureSet::DataTable::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->DataTable;
			}
			return _dataTable;
		}

		void FeatureSet::DataTable::set(DataTable ^value)
		{
			OnDataTableExcluded(_dataTable);
			_dataTable = value;
			OnDataTableIncluded(_dataTable);
		}

		void FeatureSet::OnDataTableIncluded(DataTable ^dataTable)
		{
			if (dataTable != nullptr)
			{
				dataTable->RowDeleted += gcnew System::Data::DataRowChangeEventHandler(this, &FeatureSet::DataTableRowDeleted);
			}
		}

		void FeatureSet::OnDataTableExcluded(DataTable ^dataTable)
		{
			if (dataTable != nullptr)
			{
				dataTable->RowDeleted -= gcnew System::Data::DataRowChangeEventHandler(this, &FeatureSet::DataTableRowDeleted);
			}
		}

		IEnvelope ^FeatureSet::Envelope::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Envelope;
			}

			if (_envelope == nullptr)
			{
				_envelope = gcnew Envelope();
				if (Features != nullptr && Features->Count > 0)
				{

					for (int shp = 0; shp < Features->Count; shp++)
					{
						_envelope->ExpandToInclude(Features[shp].Envelope);

					}
				}

			}
			return _envelope;
		}

		void FeatureSet::Envelope::set(IEnvelope ^value)
		{
			_envelope = value;
		}

		IFeatureList ^FeatureSet::Features::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Features;
			}
			return _features;
		}

		void FeatureSet::Features::set(IFeatureList ^value)
		{
			OnExcludeFeatures(_features);
			_features = value;

		}

		void FeatureSet::OnExcludeFeatures(IFeatureList ^features)
		{
			if (_features == nullptr)
			{
				return;
			}
			_features->FeatureAdded -= FeaturesFeatureAdded;
			_features->FeatureRemoved -= FeaturesFeatureRemoved;
		}

		void FeatureSet::OnIncludeFeatures(IFeatureList ^features)
		{
			if (_features == nullptr)
			{
				return;
			}
			_features->FeatureAdded += FeaturesFeatureAdded;
			_features->FeatureRemoved += FeaturesFeatureRemoved;
		}

		void FeatureSet::Reproject(ProjectionInfo ^targetProjection)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->Reproject(targetProjection);
			}
			Projections::Reproject::ReprojectPoints(Vertices, Projection, targetProjection, 0, Vertices->Length);
			UpdateCoordinates();
			UpdateEnvelopes();

		}

		void FeatureSet::UpdateEnvelopes()
		{
			_envelope = gcnew Envelope();
			if (Features == nullptr || Features->Count <= 0)
			{
				return;
			}
			for (int shp = 0; shp < Features->Count; shp++)
			{
				Features[shp].UpdateEnvelope();
				_envelope->ExpandToInclude(Features[shp].Envelope);

			}
		}

		Dictionary<DataRow^, IFeature^> ^FeatureSet::FeatureLookup::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->FeatureLookup;
			}
			return _featureLookup;
		}

		FeatureTypes ^FeatureSet::FeatureType::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->FeatureType;
			}
			return _featureType;
		}

		void FeatureSet::FeatureType::set(FeatureTypes ^value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->FeatureType = value;
				return;
			}
			_featureType = value;
		}

		String ^FeatureSet::Filename::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Filename;
			}
			return _filename;
		}

		void FeatureSet::Filename::set(String ^value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->Filename = value;
				return;
			}
			_filename = value;
		}

		IProgressHandler ^FeatureSet::ProgressHandler::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->ProgressHandler;
			}
			return _progressHandler;
		}

		void FeatureSet::ProgressHandler::set(IProgressHandler ^value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->ProgressHandler = value;
				return;
			}
			_progressHandler = value;
			_progressMeter = gcnew ProgressMeter(_progressHandler);
		}

		ProgressMeter ^FeatureSet::ProgressMeter::get()
		{
			return _progressMeter;
		}

		void FeatureSet::ProgressMeter::set(ProgressMeter ^value)
		{
			_progressMeter = value;
		}

		List<ShapeRange^> ^FeatureSet::ShapeIndices::get()
		{
			if (_shapeIndices == nullptr)
			{
				OnInitializeVertices();
			}
			return _shapeIndices;
		}

		array<array<double>^> ^FeatureSet::Vertices::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Vertices;
			}
			if (_verticesAreValid == false)
			{
				OnInitializeVertices();
			}
			return _vertices;
		}

		void FeatureSet::Vertices::set(array<array<double>^> ^value)
		{
			_vertices = value;
		}

		bool FeatureSet::VerticesAreValid::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->VerticesAreValid;
			}
			return _verticesAreValid;
		}

		IFeatureSet ^FeatureSet::InternalDataSet::get()
		{
			return dynamic_cast<IFeatureSet^>(DataSet::InternalDataSet);
		}

		void FeatureSet::InternalDataSet::set(IFeatureSet ^value)
		{
			DataSet::InternalDataSet = value;
		}

		void FeatureSet::OnVerticesInvalidated()
		{
			VerticesInvalidated(this, gcnew EventArgs());
		}

		void FeatureSet::UpdateCoordinates()
		{
			int i = 0;
			for each (IFeature ^f in _features)
			{
				IList<Coordinate^> ^coords = f->Coordinates; // this should be all the coordinates, for all parts of the geometry.

				if (coords == nullptr)
				{
					continue;
				}
				for each (Coordinate ^c in coords)
				{
					c->X = _vertices[i][0];
					c->Y = _vertices[i][1];
					i++;
				}
			}
		}

		void FeatureSet::OnInitializeVertices()
		{
			int count = 0;
			for each (IFeature ^f in _features)
			{
				count += f->NumPoints;
			}
			_vertices = gcnew array<array<double>^>(count);
			int i = 0;
			for each (IFeature ^f in _features)
			{
				IList<Coordinate^> ^coords = f->Coordinates; // this should be all the coordinates, for all parts of the geometry.

				if (coords == nullptr)
				{
					continue;
				}
				for each (Coordinate ^c in coords)
				{
					_vertices[i] = c->ToArray();
					// vertexValues.Add(c.Values); // essentially add a reference pointer to the internal array of values
					i++;
				}
			}
			//_vertices = vertexValues.ToArray(); // not sure, but I bet arrays a smidge faster at indexed access than lists


			_shapeIndices = gcnew List<ShapeRange^>();
			int vIndex = 0;
			for (int shp = 0; shp < _features->Count; shp++)
			{
				IFeature ^f = _features[shp];


				ShapeRange ^shx = gcnew ShapeRange(_vertices, vIndex);
				shx->NumVertices = f->NumPoints;
				_shapeIndices->Add(shx);
				f->ShapeIndex = shx;

				// for simplicity in looping, there is always at least one part. 
				// That way, the shape range can be ignored and the parts loop used instead.
				shx->Parts = gcnew List<PartRange^>();
				for (int part = 0; part < f->NumGeometries; part++)
				{
					PartRange ^prtx = gcnew PartRange(_vertices, vIndex);
					prtx->NumVertices = f->GetBasicGeometryN(part).NumPoints;
					shx->Parts->Add(prtx);

					IBasicPolygon ^bp = dynamic_cast<IBasicPolygon^>(f->GetBasicGeometryN(part));
					if (bp != nullptr && bp->NumHoles > 0)
					{
						// The part range should be adjusted to no longer include the holes
						prtx->NumVertices = bp->Shell.NumPoints;
						prtx->Holes = gcnew List<HoleRange^>(); // unlike parts, holes might have zero members.

						vIndex += bp->Shell.NumPoints; // Account for the Shell
						for each (auto hole in bp->Holes)
						{
							HoleRange ^holex = gcnew HoleRange(_vertices, vIndex);
							holex->NumVertices = hole->NumPoints;
							prtx->Holes->Add(holex);
							vIndex += hole->NumPoints;
						}

					}
					else
					{
						// This is not a polygon, so just add the number of points.
						vIndex += f->GetBasicGeometryN(part).NumPoints;
					}

				}

			}
		   // _vertices = vertexValues.ToArray();
			_verticesAreValid = true;
		}
	}
}
