#include "GraphComponent.h"

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		GraphComponent::GraphComponent()
		{
		}

		GraphComponent::GraphComponent(TopoGraphicxGIS::GeometriesGraph::Label ^inLabel)
		{
			_label = inLabel;
		}

		TopoGraphicxGIS::GeometriesGraph::Label ^GraphComponent::Label::get()
		{
			return _label;
		}

		void GraphComponent::Label::set(TopoGraphicxGIS::GeometriesGraph::Label ^value)
		{
			_label = value;
		}

		bool GraphComponent::IsInResult::get()
		{
			return _isInResult;
		}

		void GraphComponent::IsInResult::set(bool value)
		{
			_isInResult = value;
		}

		bool GraphComponent::IsCovered::get()
		{
			return _isCovered;
		}

		void GraphComponent::IsCovered::set(bool value)
		{
			_isCovered = value;
			_isCoveredSet = true;
		}

		bool GraphComponent::IsCoveredSet::get()
		{
			return _isCoveredSet;
		}

		bool GraphComponent::IsVisited::get()
		{
			return _isVisited;
		}

		void GraphComponent::IsVisited::set(bool value)
		{
			_isVisited = value;
		}

		void GraphComponent::UpdateIM(IntersectionMatrix ^im)
		{
			Assert::IsTrue(Label->GeometryCount >= 2, "found partial label");
			ComputeIM(im);
		}
	}
}
