#include "CartographicStroke.h"
#include "ILineDecoration.h"
#include "../../../RandomEM.h"
#include "LineDecoration.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		CartographicStroke::CartographicStroke()
		{

			Color = Global::RandomDarkColor(1);
			Configure();
		}

		CartographicStroke::CartographicStroke(Color ^color)
		{
			Color = color;
			Configure();
		}

		void CartographicStroke::Configure()
		{
			_joinType = LineJoinTypes::Round;
			_startCap = LineCap::Round;
			_endCap = LineCap::Round;
			_decorations = gcnew CopyList<ILineDecoration^>();
		}

		Pen ^CartographicStroke::ToPen(double scaleWidth)
		{

			Pen ^myPen = SimpleStroke::ToPen(scaleWidth);
			myPen->EndCap = _endCap;
			myPen->StartCap = _startCap;
			if (_compondArray != nullptr)
			{
				myPen->CompoundArray = _compondArray;
			}
			if (_offset != 0.0F)
			{
				array<float> ^pattern = gcnew array<float> {0, 1};
				float w = safe_cast<float>(Width);
				if (w == 0)
				{
					w = 1;
				}
				w = safe_cast<float>(scaleWidth * w);
				float w2 = (Math::Abs(_offset) + w / 2) * 2;
				if (_compondArray != nullptr)
				{
					pattern = gcnew array<float>(_compondArray->Length);
					for (int i = 0; i < _compondArray->Length; i++)
					{
						pattern[i] = _compondArray[i];
					}
				}
				for (int i = 0; i < pattern->Length; i++)
				{
					if (_offset > 0)
					{
						pattern[i] = (w / w2) * pattern[i];
					}
					else
					{
						pattern[i] = 1 - (w / w2) + (w / w2) * pattern[i];
					}
				}
				myPen->CompoundArray = pattern;
				myPen->Width = w2;
			}
			if (_dashPattern != nullptr)
			{
				myPen->DashPattern = _dashPattern;
			}
			else
			{
				if (myPen->DashStyle == DashStyle->Custom)
				{
					myPen->DashStyle = DashStyle->Solid;
				}
			}
			switch (_joinType)
			{
				case LineJoinTypes::Bevel:
					myPen->LineJoin = LineJoin::Bevel;
					break;
				case LineJoinTypes::Mitre:
					myPen->LineJoin = LineJoin::Miter;
					break;
				case LineJoinTypes::Round:
					myPen->LineJoin = LineJoin::Round;
					break;
			}
			return myPen;
		}

		void CartographicStroke::DrawPath(Graphics ^g, GraphicsPath ^path, double scaleWidth)
		{

			SimpleStroke::DrawPath(g, path, scaleWidth); // draw the actual line
			if (Decorations != nullptr)
			{
				for each (ILineDecoration ^decoration in Decorations)
				{
					decoration->Draw(g, path, scaleWidth);
				}
			}
		}

		array<float> ^CartographicStroke::CompoundArray::get()
		{
			return _compondArray;
		}

		void CartographicStroke::CompoundArray::set(array<float> ^value)
		{
			_compondArray = value;
		}

		DashCap ^CartographicStroke::DashCap::get()
		{
			return _dashCap;
		}

		void CartographicStroke::DashCap::set(DashCap ^value)
		{
			_dashCap = value;
		}

		array<float> ^CartographicStroke::DashPattern::get()
		{
			return _dashPattern;
		}

		void CartographicStroke::DashPattern::set(array<float> ^value)
		{
			_dashPattern = value;
		}

		ICopyList<ILineDecoration^> ^CartographicStroke::Decorations::get()
		{
			return _decorations;
		}

		void CartographicStroke::Decorations::set(ICopyList<ILineDecoration^> ^value)
		{
			_decorations = value;
		}

		LineCap ^CartographicStroke::EndCap::get()
		{
			return _endCap;
		}

		void CartographicStroke::EndCap::set(LineCap ^value)
		{
			_endCap = value;
		}

		LineJoinTypes CartographicStroke::JoinType::get()
		{
			return _joinType;
		}

		void CartographicStroke::JoinType::set(LineJoinTypes value)
		{
			_joinType = value;
		}

		LineCap ^CartographicStroke::StartCap::get()
		{
			return _startCap;
		}

		void CartographicStroke::StartCap::set(LineCap ^value)
		{
			_startCap = value;
		}

		array<bool> ^CartographicStroke::DashButtons::get()
		{
			return _dashButtons;
		}

		void CartographicStroke::DashButtons::set(array<bool> ^value)
		{
			_dashButtons = value;
		}

		array<bool> ^CartographicStroke::CompoundButtons::get()
		{
			return _compoundButtons;
		}

		void CartographicStroke::CompoundButtons::set(array<bool> ^value)
		{
			_compoundButtons = value;
		}

		float CartographicStroke::Offset::get()
		{
			return _offset;
		}

		void CartographicStroke::Offset::set(float value)
		{
			_offset = value;
		}

		void CartographicStroke::OnRandomize(Random ^generator)
		{
			SimpleStroke::OnRandomize(generator);
			DashStyle = DashStyle->Custom;
			_dashCap = TopoGraphicxGIS::Drawing::RandomEM::NextEnum<DashCap^>(generator);
			_startCap = TopoGraphicxGIS::Drawing::RandomEM::NextEnum<LineCap^>(generator);
			_endCap = TopoGraphicxGIS::Drawing::RandomEM::NextEnum<LineCap^>(generator);
			_dashButtons = TopoGraphicxGIS::Drawing::RandomEM::NextBoolArray(generator, 1, 20);
			_compoundButtons = TopoGraphicxGIS::Drawing::RandomEM::NextBoolArray(generator, 1, 5);
			_offset = TopoGraphicxGIS::Drawing::RandomEM::NextFloat(generator, 10);
			_joinType = TopoGraphicxGIS::Drawing::RandomEM::NextEnum<LineJoinTypes>(generator);
			int len = generator->Next(0, 1);
			if (len > 0)
			{
				_decorations->Clear();
				LineDecoration ^ld = gcnew LineDecoration();
				ld->Randomize(generator);
				_decorations->Add(ld);
			}

		}
	}
}
