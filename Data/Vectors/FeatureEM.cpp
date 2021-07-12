using namespace System;

#include "FeatureEM.h"
#include "IFeature.h"
#include "Feature.h"
#include "IFeatureSet.h"

using namespace System::Collections::Generic;
using namespace System::Data;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		double FeatureEM::Area(IFeature ^self)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Area;
		}

		IFeature ^FeatureEM::Buffer(IFeature ^self, double distance)
		{
			IGeometry ^g = Geometry::FromBasicGeometry(self->BasicGeometry).Buffer(distance);
			return gcnew Feature(g);
		}

		IFeature ^FeatureEM::Buffer(IFeature ^self, double distance, IFeatureSet ^destinationFeatureset)
		{

			IFeature ^f = Buffer(self, distance);
			destinationFeatureset->Features->Add(f);
			for each (DataColumn ^dc in destinationFeatureset->DataTable->Columns)
			{
				if (self->DataRow[dc->ColumnName] != nullptr)
				{
					f->DataRow[dc->ColumnName] = self->DataRow[dc->ColumnName];
				}
			}
			return f;
		}

		IFeature ^FeatureEM::Centroid(IFeature ^self)
		{
			return gcnew Feature(Geometry::FromBasicGeometry(self->BasicGeometry).Centroid);
		}

		bool FeatureEM::Contains(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry)->Contains(Geometry::FromBasicGeometry(other->BasicGeometry));
		}

		bool FeatureEM::Contains(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry)->Contains(other);
		}

		IFeature ^FeatureEM::ConvexHull(IFeature ^self)
		{
			return gcnew Feature(Geometry::FromBasicGeometry(self->BasicGeometry).ConvexHull());
		}

		IFeature ^FeatureEM::ConvexHull(IFeature ^self, IFeatureSet ^destinationFeatureset)
		{
			IFeature ^f = ConvexHull(self);
			destinationFeatureset->Features->Add(f);
			for each (DataColumn ^dc in destinationFeatureset->DataTable->Columns)
			{
				if (self->DataRow[dc->ColumnName] != nullptr)
				{
					f->DataRow[dc->ColumnName] = self->DataRow[dc->ColumnName];
				}
			}
			return f;
		}

		bool FeatureEM::CoveredBy(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).CoveredBy(Geometry::FromBasicGeometry(other));
		}

		bool FeatureEM::CoveredBy(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).CoveredBy((other));
		}

		bool FeatureEM::Covers(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Covers(Geometry::FromBasicGeometry(other));
		}

		bool FeatureEM::Covers(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Covers(other);
		}

		bool FeatureEM::Crosses(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Crosses(Geometry::FromBasicGeometry(other));
		}

		bool FeatureEM::Crosses(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Crosses(other);
		}

		IFeature ^FeatureEM::Difference(IFeature ^self, IFeature ^other)
		{
			if (other == nullptr)
			{
				return self->Copy();
			}
			IGeometry ^g = Geometry::FromBasicGeometry(self->BasicGeometry).Difference(Geometry::FromBasicGeometry(other->BasicGeometry));
			if (g == nullptr)
			{
				return nullptr;
			}
			if (g->IsEmpty)
			{
				return nullptr;
			}
			return gcnew Feature(g);
		}

		IFeature ^FeatureEM::Difference(IFeature ^self, IGeometry ^other)
		{
			if (other == nullptr)
			{
				return self->Copy();
			}
			IGeometry ^g = Geometry::FromBasicGeometry(self->BasicGeometry).Difference(other);
			if (g == nullptr)
			{
				return nullptr;
			}
			if (g->IsEmpty)
			{
				return nullptr;
			}
			return gcnew Feature(g);
		}

		IFeature ^FeatureEM::Difference(IFeature ^self, IFeature ^other, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType)
		{
			IFeature ^f = Difference(self, other);
			if (f != nullptr)
			{
				UpdateFields(self, other, f, destinationFeatureSet, joinType);
			}
			return f;
		}

		void FeatureEM::UpdateFields(IFeature ^self, IFeature ^other, IFeature ^result, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType)
		{
			if (destinationFeatureSet->FeatureType != result->FeatureType)
			{
				return;
			}
			destinationFeatureSet->Features->Add(result);
			if (joinType == FieldJoinType::None)
			{
				return;
			}
			if (joinType == FieldJoinType::All)
			{
				// This overly complex mess is concerned with preventing duplicate field names.
				// This assumes that numbers were appended when duplicates occured, and will
				// repeat the process here to establish one set of string names and values.
				Dictionary<String^, Object^> ^Mappings = gcnew Dictionary<String^, Object^>();
				for each (DataColumn ^dc in self->ParentFeatureSet->DataTable->Columns)
				{
					String ^name = dc->ColumnName;
					int i = 1;
					while (Mappings->ContainsKey(name))
					{
						name = dc->ColumnName + i;
						i++;
					}
					Mappings->Add(name, self->DataRow[dc->ColumnName]);
				}
				for each (DataColumn ^dc in other->ParentFeatureSet->DataTable->Columns)
				{
					String ^name = dc->ColumnName;
					int i = 1;
					while (Mappings->ContainsKey(name))
					{
						name = dc->ColumnName + i;
						i++;
					}
					Mappings->Add(name, other->DataRow[dc->ColumnName]);
				}
				for each (KeyValuePair<String^, Object^> ^pair in Mappings)
				{
					if (result->DataRow[pair.Key] != nullptr)
					{
						result->DataRow[pair.Key] = pair.Value;
					}
				}
			}
			if (joinType == FieldJoinType::LocalOnly)
			{
				for each (DataColumn ^dc in destinationFeatureSet->DataTable->Columns)
				{
					if (self->DataRow->Table->Columns->Contains(dc->ColumnName))
					{
						result->DataRow[dc->ColumnName] = self->DataRow[dc->ColumnName];
					}

				}
			}
			if (joinType == FieldJoinType::ForeignOnly)
			{
				for each (DataColumn ^dc in destinationFeatureSet->DataTable->Columns)
				{
					if (other->DataRow[dc->ColumnName] != nullptr)
					{
						result->DataRow[dc->ColumnName] = self->DataRow[dc->ColumnName];
					}
				}
			}

		}

		bool FeatureEM::Disjoint(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Disjoint(Geometry::FromBasicGeometry(other));
		}

		bool FeatureEM::Disjoint(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Disjoint(other);
		}

		double FeatureEM::Distance(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Distance(Geometry::FromBasicGeometry(other));
		}

		double FeatureEM::Distance(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Distance(other);
		}

		IFeature ^FeatureEM::Intersection(IFeature ^self, IFeature ^other)
		{
			IGeometry ^g = Geometry::FromBasicGeometry(self->BasicGeometry).Intersection(Geometry::FromBasicGeometry(other->BasicGeometry));
			if (g == nullptr)
			{
				return nullptr;
			}
			if (g->IsEmpty)
			{
				return nullptr;
			}
			return gcnew Feature(g);
		}

		IFeature ^FeatureEM::Intersection(IFeature ^self, IGeometry ^other)
		{
			IGeometry ^g = Geometry::FromBasicGeometry(self->BasicGeometry).Intersection(other);
			if (g == nullptr)
			{
				return nullptr;
			}
			if (g->IsEmpty)
			{
				return nullptr;
			}
			return gcnew Feature(g);
		}

		IFeature ^FeatureEM::Intersection(IFeature ^self, IFeature ^other, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType)
		{
			IFeature ^f = Intersection(self, other);
			if (f != nullptr)
			{
				UpdateFields(self, other, f, destinationFeatureSet, joinType);
			}
			return f;
		}

		bool FeatureEM::Intersects(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Intersects(Geometry::FromBasicGeometry(other->BasicGeometry));
		}

		bool FeatureEM::Intersects(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Intersects(other);
		}

		bool FeatureEM::Intersects(IFeature ^self, Coordinate ^coordinate)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Intersects(gcnew Point(coordinate));
		}

		bool FeatureEM::IsWithinDistance(IFeature ^self, IFeature ^other, double distance)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).IsWithinDistance(Geometry::FromBasicGeometry(other->BasicGeometry), distance);
		}

		bool FeatureEM::IsWithinDistance(IFeature ^self, IGeometry ^other, double distance)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).IsWithinDistance(other, distance);
		}

		bool FeatureEM::Overlaps(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Overlaps(Geometry::FromBasicGeometry(other->BasicGeometry));
		}

		bool FeatureEM::Overlaps(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Overlaps(other);
		}

		bool FeatureEM::Relates(IFeature ^self, IFeature ^other, String ^intersectionPattern)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Relate(Geometry::FromBasicGeometry(other->BasicGeometry), intersectionPattern);
		}

		bool FeatureEM::Relates(IFeature ^self, IGeometry ^other, String ^intersectionPattern)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Relate(other, intersectionPattern);
		}

		IFeature ^FeatureEM::SymmetricDifference(IFeature ^self, IFeature ^other)
		{
			IGeometry ^g = Geometry::FromBasicGeometry(self->BasicGeometry).SymmetricDifference(Geometry::FromBasicGeometry(other->BasicGeometry));
			if (g == nullptr)
			{
				return nullptr;
			}
			if (g->IsEmpty)
			{
				return nullptr;
			}
			return gcnew Feature(g);
		}

		IFeature ^FeatureEM::SymmetricDifference(IFeature ^self, IGeometry ^other)
		{
			IGeometry ^g = Geometry::FromBasicGeometry(self->BasicGeometry).SymmetricDifference(other);
			if (g == nullptr)
			{
				return nullptr;
			}
			if (g->IsEmpty)
			{
				return nullptr;
			}
			return gcnew Feature(g);
		}

		IFeature ^FeatureEM::SymmetricDifference(IFeature ^self, IFeature ^other, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType)
		{
			IFeature ^f = SymmetricDifference(self, other);
			if (f != nullptr)
			{
				UpdateFields(self, other, f, destinationFeatureSet, joinType);
			}
			return f;
		}

		bool FeatureEM::Touches(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Touches(Geometry::FromBasicGeometry(other->BasicGeometry));
		}

		bool FeatureEM::Touches(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Touches(other);
		}

		IFeature ^FeatureEM::Union(IFeature ^self, IFeature ^other)
		{
			IGeometry ^g = Geometry::FromBasicGeometry(self->BasicGeometry).Union(Geometry::FromBasicGeometry(other->BasicGeometry));
			if (g == nullptr)
			{
				return nullptr;
			}
			if (g->IsEmpty)
			{
				return nullptr;
			}
			return gcnew Feature(g);
		}

		IFeature ^FeatureEM::Union(IFeature ^self, IGeometry ^other)
		{
			IGeometry ^g = Geometry::FromBasicGeometry(self->BasicGeometry).Union(other);
			if (g == nullptr)
			{
				return nullptr;
			}
			if (g->IsEmpty)
			{
				return nullptr;
			}
			return gcnew Feature(g);
		}

		IFeature ^FeatureEM::Union(IFeature ^self, IFeature ^other, IFeatureSet ^destinationFeatureSet, FieldJoinType joinType)
		{
			IFeature ^f = Union(self, other);
			if (f != nullptr)
			{
				UpdateFields(self, other, f, destinationFeatureSet, joinType);
			}
			return f;
		}

		bool FeatureEM::Within(IFeature ^self, IFeature ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Within(Geometry::FromBasicGeometry(other->BasicGeometry));
		}

		bool FeatureEM::Within(IFeature ^self, IGeometry ^other)
		{
			return Geometry::FromBasicGeometry(self->BasicGeometry).Within(other);
		}
	}
}
