#include "PrecisionModel.h"

using namespace System;
using namespace System::Diagnostics;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		PrecisionModel::PrecisionModel()
		{
			// default is floating precision
			modelType = PrecisionModels::Floating;
		}

		PrecisionModel::PrecisionModel(PrecisionModels modelType)
		{
			this->modelType = modelType;

			if (modelType == PrecisionModels::Fixed)
			{
				Scale = 1.0;
			}
		}

		PrecisionModel::PrecisionModel(double scale, double offsetX, double offsetY)
		{
			modelType = PrecisionModels::Fixed;
			Scale = scale;
		}

		PrecisionModel::PrecisionModel(double scale)
		{
			modelType = PrecisionModels::Fixed;
			Scale = scale;
		}

		PrecisionModel::PrecisionModel(PrecisionModel ^pm)
		{
			modelType = pm->modelType;
			scale = pm->scale;
		}

		int PrecisionModel::GetHashCode()
		{
			return __super::GetHashCode();
		}

		bool PrecisionModel::IsFloating::get()
		{
			return modelType == PrecisionModels::Floating || modelType == PrecisionModels::FloatingSingle;
		}

		int PrecisionModel::MaximumSignificantDigits::get()
		{
			switch (modelType)
			{
				case PrecisionModels::Floating:
					return FloatingPrecisionDigits;
				case PrecisionModels::FloatingSingle:
					return FloatingSinglePrecisionDigits;
				case PrecisionModels::Fixed:
					return FixedPrecisionDigits + safe_cast<int>(Math::Ceiling(Math::Log(Scale) / Math::Log(10)));
				default:
					throw gcnew ArgumentOutOfRangeException(modelType.ToString());
			}
		}

		double PrecisionModel::Scale::get()
		{
			return scale;
		}

		void PrecisionModel::Scale::set(double value)
		{
			this->scale = Math::Abs(value);
		}

		PrecisionModels PrecisionModel::GetPrecisionModelType()
		{
			return modelType;
		}

		double PrecisionModel::OffsetX::get()
		{
			//We actually don't use offsetX and offsetY anymore ... [Jon Aquino]
			return 0;
		}

		double PrecisionModel::OffsetY::get()
		{
			return 0;
		}

		void PrecisionModel::ToInternal(Coordinate ^cexternal, Coordinate ^cinternal)
		{
			if (IsFloating)
			{
				cinternal->X = cexternal->X;
				cinternal->Y = cexternal->Y;
			}
			else
			{
				cinternal->X = MakePrecise(cexternal->X);
				cinternal->Y = MakePrecise(cexternal->Y);
			}
			cinternal->Z = cexternal->Z;
		}

		Coordinate ^PrecisionModel::ToInternal(Coordinate ^cexternal)
		{
			Coordinate ^cinternal = gcnew Coordinate(cexternal);
			MakePrecise(cinternal);
			return cinternal;
		}

		Coordinate ^PrecisionModel::ToExternal(Coordinate ^cinternal)
		{
			Coordinate ^cexternal = gcnew Coordinate(cinternal);
			return cexternal;
		}

		void PrecisionModel::ToExternal(Coordinate ^cinternal, Coordinate ^cexternal)
		{
			cexternal->X = cinternal->X;
			cexternal->Y = cinternal->Y;
		}

		double PrecisionModel::MakePrecise(double val)
		{
			  if (modelType == PrecisionModels::FloatingSingle)
			  {
				  float floatSingleVal = safe_cast<float>(val);
				  return safe_cast<double>(floatSingleVal);
			  }
			if (modelType == PrecisionModels::Fixed)
			{
				  // return Math.Round(val * scale) / scale;          // Diego Guidi say's: i use the Java Round algorithm (used in JTS 1.6)
																	// Java Rint method, used in JTS 1.5, was consistend with .NET Round algorithm
				return Math::Floor(((val * scale) + 0.5) / scale);
			}
			return val; // modelType == FLOATING - no rounding necessary
		}

		void PrecisionModel::MakePrecise(Coordinate ^coord)
		{
			// optimization for full precision
			if (modelType == PrecisionModels::Floating)
			{
				return;
			}

			coord->X = MakePrecise(coord->X);
			coord->Y = MakePrecise(coord->Y);

			//MD says it's OK that we're not makePrecise'ing the z [Jon Aquino]
		}

		String ^PrecisionModel::ToString()
		{
			  String ^description = "UNKNOWN";
			  if (modelType == PrecisionModels::Floating)
			  {
				  description = "Floating";
			  }
			else if (modelType == PrecisionModels::FloatingSingle)
			{
				  description = "Floating-Single";
			}
			else if (modelType == PrecisionModels::Fixed)
			{
				  description = "Fixed (Scale=" + Scale + ")";
			}
			  return description;
		}

		bool PrecisionModel::Equals(Object ^other)
		{
			if (other == nullptr)
			{
				return false;
			}
			if (!(dynamic_cast<PrecisionModel^>(other) != nullptr))
			{
				return false;
			}
			PrecisionModel ^otherPrecisionModel = safe_cast<PrecisionModel^>(other);
			return modelType == otherPrecisionModel->modelType && scale == otherPrecisionModel->scale;
		}

		bool PrecisionModel::operator == (PrecisionModel ^obj1, PrecisionModel ^obj2)
		{
			return Object::Equals(obj1, obj2);
		}

		bool PrecisionModel::operator != (PrecisionModel ^obj1, PrecisionModel ^obj2)
		{
			return !(obj1 == obj2);
		}

		int PrecisionModel::CompareTo(Object ^o)
		{
			PrecisionModel ^other = safe_cast<PrecisionModel^>(o);

			int sigDigits = MaximumSignificantDigits;
			int otherSigDigits = other->MaximumSignificantDigits;
			return (sigDigits).CompareTo(otherSigDigits);
		}
	}
}
