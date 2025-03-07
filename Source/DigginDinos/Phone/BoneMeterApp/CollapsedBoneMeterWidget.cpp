// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#include "CollapsedBoneMeterWidget.h"
#include "Components/Image.h"
void UCollapsedBoneMeterWidget::SetNeedle(float angle)
{
	Needle->SetRenderTransformAngle(angle);
}
