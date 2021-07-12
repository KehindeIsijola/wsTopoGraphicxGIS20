using namespace System;

#include "FeatureSetEM.h"
#include "IFeatureSet.h"
#include "FeatureSet.h"
#include "IFeature.h"
#include "FeatureEM.h"

using namespace System::Collections::Generic;
using namespace System::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		IFeatureSet ^FeatureSetEM::Buffer(IFeatureSet ^self, double distance, bool copyAttributes)
		{
			// Dimension the new, output featureset.  Buffered shapes are polygons, even if the 
			// original geometry is a point or a line.
			IFeatureSet ^result = gcnew FeatureSet(FeatureTypes::Polygon);


			// Cycle through the features, and buffer each one separately.
			for each (IFeature ^original in self->Features)
			{
				// Actually calculate the buffer geometry.
				IFeature ^buffer = original->Buffer(distance);

				// If copyAttributes is true, then this will copy those attributes from the original.
				if (copyAttributes)
				{
					// Accessing the attributes should automatically load them from the datasource if
					// they haven't been loaded already.
					buffer->CopyAttributes(original);
				}

				// Add the resulting polygon to the featureset
				result->Features->Add(buffer);
			}
			return result;
		}

		IFeatureSet ^FeatureSetEM::CombinedFields(IFeatureSet ^self, IFeatureSet ^other)
		{
			IFeatureSet ^result = gcnew FeatureSet(self->FeatureType);
			Dictionary<String^, DataColumn^> ^resultColumns = gcnew Dictionary<String^, DataColumn^>();
			for each (DataColumn ^dc in self->DataTable->Columns)
			{
				String ^name = dc->ColumnName;
				int i = 1;
				while (resultColumns->ContainsKey(name))
				{
					name = dc->ColumnName + i;
					i++;
				}
				resultColumns->Add(name, dc);
			}
			for each (DataColumn ^dc in other->DataTable->Columns)
			{
				String ^name = dc->ColumnName;
				int i = 1;
				while (resultColumns->ContainsKey(name))
				{
					name = dc->ColumnName + i;
					i++;
				}
				resultColumns->Add(name, dc);
			}
			for each (KeyValuePair<String^, DataColumn^> ^pair in resultColumns)
			{
				result->DataTable->Columns->Add(gcnew DataColumn(pair.Key, pair.Value->DataType));
			}
			return result;
		}

		IFeatureSet ^FeatureSetEM::Dissolve(IFeatureSet ^self, String ^fieldName)
		{
			Dictionary<Object^, IFeature^> ^resultFeatures = gcnew Dictionary<Object^, IFeature^>();
			IFeatureSet ^result = gcnew FeatureSet(self->FeatureType);
			result->DataTable->Columns->Add(fieldName, self->DataTable->Columns[fieldName].DataType);

			for each (IFeature ^feature in self->Features)
			{
				Object ^value = feature->DataRow[fieldName];
				if (resultFeatures->ContainsKey(value))
				{
					IFeature ^union_Renamed = TopoGraphicxGIS::Data::FeatureEM::Union(resultFeatures[value], feature);
					union_Renamed->DataRow = result->DataTable->NewRow();
					union_Renamed->DataRow[fieldName] = value;
					resultFeatures[value] = union_Renamed;
				}
				else
				{
					IFeature ^union_Renamed = feature->Copy();
					union_Renamed->DataRow = result->DataTable->NewRow();
					union_Renamed->DataRow[fieldName] = value;
					resultFeatures->Add(value, feature);
				}
			}

			for each (IFeature ^feature in resultFeatures->Values)
			{
				result->Features->Add(feature);
			}
			return result;
		}

		IFeatureSet ^FeatureSetEM::Intersection(IFeatureSet ^self, IFeatureSet ^other, FieldJoinType joinType, IProgressHandler ^progHandler)
		{

			IFeatureSet ^result = nullptr;
			ProgressMeter ^pm = gcnew ProgressMeter(progHandler, "Calculating Intersection", self->Features->Count);
			if (joinType == FieldJoinType::All)
			{
				result = CombinedFields(self, other);
				// Intersection is symetric, so only consider I X J where J <= I
				int i = 0;
				for each (IFeature ^selfFeature in self->Features)
				{
					List<IFeature^> ^potentialOthers = other->Select(selfFeature->Envelope);
					for each (IFeature ^otherFeature in potentialOthers)
					{
						selfFeature->Intersection(otherFeature, result, joinType);

					}
					pm->CurrentValue = i;
					i++;
				}
				pm->Reset();
			}
			if (joinType == FieldJoinType::LocalOnly)
			{
				result = gcnew FeatureSet();
				result->CopyTableSchema(self);
				result->FeatureType = self->FeatureType;
				IFeature ^union_Renamed;
				pm = gcnew ProgressMeter(progHandler, "Calculating Union", other->Features->Count);
				if (other->Features != nullptr && other->Features->Count > 0)
				{
					union_Renamed = other->Features[0];
					for (int i = 1; i < other->Features->Count; i++)
					{
						union_Renamed = union_Renamed->Union(other->Features[i]);
						pm->CurrentValue = i;
					}
					pm->Reset();
					pm = gcnew ProgressMeter(progHandler, "Calculating Intersections", self->Features->Count);
					int j = 0;
					for each (IFeature ^selfFeature in self->Features)
					{
						IFeature ^test = selfFeature->Intersection(union_Renamed, result, joinType);
						if (test != nullptr)
						{
							if (test->BasicGeometry != nullptr)
							{
								if (test->FeatureType == result->FeatureType)
								{
									result->Features->Add(test);
								}
							}
						}
						pm->CurrentValue = j;
						j++;
					}
					pm->Reset();
				}


			}
			if (joinType == FieldJoinType::ForeignOnly)
			{
				result = gcnew FeatureSet();
				result->CopyTableSchema(other);
				IFeature ^union_Renamed;
				if (self->Features != nullptr && self->Features->Count > 0)
				{
					pm = gcnew ProgressMeter(progHandler, "Calculating Union", self->Features->Count);
					union_Renamed = self->Features[0];
					for (int i = 1; i < self->Features->Count; i++)
					{
						union_Renamed = union_Renamed->Union(self->Features[i]);
						pm->CurrentValue = i;
					}
					pm->Reset();
					if (other->Features != nullptr)
					{
						pm = gcnew ProgressMeter(progHandler, "Calculating Intersection", other->Features->Count);
						int j = 0;
						for each (IFeature ^otherFeature in other->Features)
						{
							IFeature ^test = otherFeature->Intersection(union_Renamed, result, joinType);
							if (test->BasicGeometry != nullptr)
							{
								result->Features->Add(test);
							}
							pm->CurrentValue = j;
							j++;
						}
					}
					pm->Reset();
				}


			}
			return result;

		}
	}
}
