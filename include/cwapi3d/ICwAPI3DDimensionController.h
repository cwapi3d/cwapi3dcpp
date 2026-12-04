/// @file
/// Copyright (C) 2023 cadwork informatik AG
///
/// This file is part of the CwAPI3D module for cadwork 3d.
///
/// @ingroup       CwAPI3D
/// @since         30.0
/// @author        Paquet
/// @date          2023-05-15

#pragma once

#include "ICwAPI3DElementIDList.h"
#include "ICwAPI3DString.h"
#include "ICwAPI3DVertexList.h"

namespace CwAPI3D
{
  namespace Interfaces
  {
    /// @interface ICwAPI3DDimensionController
    class ICwAPI3DDimensionController
    {
    public:
      /// @brief Retrieves the last error message.
      /// @param[out] aErrorCode [int32_t*] A pointer to an integer where the error code will be stored.
      /// @return [@ref ICwAPI3DString*] A string containing the last error message.
      virtual ICwAPI3DString* getLastError(int32_t* aErrorCode) = 0;

      /// @brief Creates a dimension element to measure distances on 3D parts.
      /// @details Creates a dimension annotation in 3D space. The dimension is drawn on a plane
      /// defined by its normal and offset distance. Points added to the dimension are projected
      /// onto this plane, and dimension segments are automatically created between consecutive points.
      /// @param[in] aXl [@ref vector3D] The direction vector defining the dimension line axis
      /// (the direction of the measurement arrow). Can be aligned with X, Y, Z axes or any 3D direction.
      /// @param[in] aPlaneNormal [@ref vector3D] The normal vector defining the orientation of
      /// the dimension plane.
      /// @param[in] aDistance [@ref vector3D] The offset vector from the dimensioned geometry
      /// to where the dimension line is drawn. Can offset in any direction.
      /// @param[in] aDimensionPoints [@ref ICwAPI3DVertexList*] A list of dimension points to measure.
      /// At least 2 points are needed for a valid dimension measurement, but the points can be
      /// added later using addSegment(). Points are projected onto the dimension plane.
      /// @return [@ref elementID] The element ID of the created dimension element.
      /// @par Example:
      /// @code{.cpp}
      /// // Create a list of dimension points
      /// ICwAPI3DVertexList lListPoints;
      /// lListPoints.append(vector3D{0, 0, 0});
      /// lListPoints.append(vector3D{1000, 0, 0});
      /// lListPoints.append(vector3D{2000, 500, 0});
      /// lListPoints.append(vector3D{3000, 200, 0});
      /// lListPoints.append(vector3D{4000, 360, 0});
      /// lListPoints.append(vector3D{6000, 451, 0});
      /// // Create the dimension element
      /// elementID lIdDimension = aFactory.getDimensionController()->createDimension(
      ///                          vector3D{1, 0, 0}, // xl - dimension arrow direction
      ///                          vector3D{0, 1, 0}, // plane_normal
      ///                          vector3D{0, 0, 500}, // distance - offset from geometry
      ///                          &lListPoints); // dimension_points
      /// @endcode
      virtual elementID createDimension(vector3D aXl, vector3D aPlaneNormal, vector3D aDistance, ICwAPI3DVertexList* aDimensionPoints) = 0;

      /// @brief Sets the orientation of a dimension element.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aViewDir [@ref vector3D] The view direction vector.
      /// @param[in] aViewDirUp [@ref vector3D] The view direction up vector.
      virtual void setOrientation(ICwAPI3DElementIDList* aElementIdList, vector3D aViewDir, vector3D aViewDirUp) = 0;

      /// @brief Adds a point to an existing dimension element.
      /// @details Adds a new point to the dimension's point list. A dimension segment is automatically
      /// created between this point and the previous point. This method can be called multiple times
      /// to progressively add more measurement points to the dimension.
      /// @param[in] aElementId [@ref elementID] The dimension element ID.
      /// @param[in] aSegment [@ref vector3D] The point to add to the dimension (despite the parameter name,
      /// this is a point, not a segment).
      virtual void addSegment(elementID aElementId, vector3D aSegment) = 0;

      /// @brief Sets the precision/decimal places of a dimension element.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aPrecision [uint32_t] The precision/decimal places to set.
      virtual void setPrecision(ICwAPI3DElementIDList* aElementIdList, uint32_t aPrecision) = 0;

      /// @brief Sets the text size a dimension element.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aTextSize [double] The text size to set.
      virtual void setTextSize(ICwAPI3DElementIDList* aElementIdList, double aTextSize) = 0;

      /// @brief Sets the line thickness a dimension element.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aThickness [double] The line thickness to set.
      virtual void setLineThickness(ICwAPI3DElementIDList* aElementIdList, double aThickness) = 0;

      /// @brief Sets if the total dimension is shown in a dimension element.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aTotal [bool] True if the total dimension should be shown, false otherwise.
      virtual void setTotalDimension(ICwAPI3DElementIDList* aElementIdList, bool aTotal) = 0;

      /// @brief Sets the text color a dimension element.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aColorID [@ref colorID] The color ID to set for the text.
      virtual void setTextColor(ICwAPI3DElementIDList* aElementIdList, colorID aColorID) = 0;

      /// @brief Sets the line color a dimension element.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aColorID [@ref colorID] The color ID to set for the line.
      virtual void setLineColor(ICwAPI3DElementIDList* aElementIdList, colorID aColorID) = 0;

      /// @brief Sets the default anchor length a dimension element.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aLength [double] The default anchor length to set.
      virtual void setDefaultAnchorLength(ICwAPI3DElementIDList* aElementIdList, double aLength) = 0;

      /// @brief Sets the distance vector between the points and the line.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aDistance [@ref vector3D] The distance vector to set.
      virtual void setDistance(ICwAPI3DElementIDList* aElementIdList, vector3D aDistance) = 0;

      /// @brief Sets if distance and texts are shifted.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aShifted [bool] True if the distance and texts should be shifted, false otherwise.
      virtual void shiftDistanceAndTexts(ICwAPI3DElementIDList* aElementIdList, bool aShifted) = 0;

      /// @brief Gets all dimension points ordered by dimension direction.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref ICwAPI3DVertexList*] A list of dimension points.
      virtual ICwAPI3DVertexList* getDimensionPoints(elementID aElementId) = 0;

      /// @brief Gets the default anchor length.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [double] The default anchor length.
      virtual double getDefaultAnchorLength(elementID aElementId) = 0;

      /// @brief Get the distance to the dimension reference point. The point is in the plane of the dimensioning.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref vector3D] The distance vector from the anchor point to the dimension reference point.
      virtual vector3D getDistance(elementID aElementId) = 0;

      /// @brief Get the plane normal.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref vector3D] The plane normal vector.
      virtual vector3D getPlaneNormal(elementID aElementId) = 0;

      /// @brief Get the plane x direction.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref vector3D] The plane x direction vector.
      virtual vector3D getPlaneXl(elementID aElementId) = 0;

      /// @brief Get count of segments.
      /// @details Counts the raw segments of the dimension. Edge segments are not merged, so the count can differ
      ///          from the number of points returned by @ref getDimensionPoints; use this count as the bound for
      ///          @ref getSegmentDistance and @ref getSegmentDirection.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [int] The number of raw segments in the dimension element; 0 for an invalid or non-dimension id.
      virtual int getSegmentCount(elementID aElementId) = 0;

      /// @brief Get the distance from the anchor point to the dimension segment.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @param[in] aSegmentIndex [int] The index of the segment, from 0 to @ref getSegmentCount - 1.
      /// @return [double] The distance from the anchor point to the dimension segment; 0.0 for a negative or
      ///         too large index, or an invalid id.
      virtual double getSegmentDistance(elementID aElementId, int aSegmentIndex) = 0;

      /// @brief Get the normalized direction from the anchor point to the point on the dimension.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @param[in] aSegmentIndex [int] The index of the segment, from 0 to @ref getSegmentCount - 1.
      /// @return [@ref vector3D] The normalized direction vector; a zero vector for a negative or too large index,
      ///         or an invalid id.
      virtual vector3D getSegmentDirection(elementID aElementId, int aSegmentIndex) = 0;

      /// @brief Query whether the visualisation of the overall dimension is set for a dimension element.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [bool] True if the visualisation is set, false otherwise. For elements that are not of type dimension, the return value is per default false.
      virtual bool getTotalDimension(elementID aElementId) = 0;

      /// @brief Gets the base format of a Dimension Element.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref DimensionBaseFormat] the format used for the dimension. Enum value `None` may indicate that something went during
      /// while retrieving the value due to e.g. the element not being a valid dimension.
      virtual CwAPI3D::DimensionBaseFormat getDimensionBaseFormat(const CwAPI3D::elementID aElementId) = 0;

      /// @brief Gets the number of decimal places shown in the texts of a dimension element.
      /// @details Counterpart of @ref setPrecision; returns the value as stored, without range check.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [uint32_t] The precision (number of decimals); 0 for an invalid or non-dimension id.
      /// @since 33.0
      virtual uint32_t getPrecision(elementID aElementId) = 0;

      /// @brief Gets the text size of a dimension element.
      /// @details Counterpart of @ref setTextSize.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [double] The text size in mm; 0.0 for an invalid or non-dimension id.
      /// @since 33.0
      virtual double getTextSize(elementID aElementId) = 0;

      /// @brief Gets the line thickness of a dimension element.
      /// @details Counterpart of @ref setLineThickness; returns the value exactly as stored by it.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [double] The line thickness; 0.0 for an invalid or non-dimension id.
      /// @since 33.0
      virtual double getLineThickness(elementID aElementId) = 0;

      /// @brief Gets the text color of a dimension element as RGB.
      /// @details The dimension stores RGB, not a cadwork color id, so the exact color is returned even when it was
      ///          not set from the cadwork palette. After @ref setTextColor with a @ref colorID the result equals the
      ///          RGB of that palette entry.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref colorRGB] The text color, each channel 0..255; {0,0,0} for an invalid or non-dimension id.
      /// @par Example:
      /// @code{.cpp}
      /// const colorRGB lColor = aFactory.getDimensionController()->getTextColor(lDimensionId);
      /// wprintf(L"text color: %u %u %u\n", lColor.mR, lColor.mG, lColor.mB);
      /// @endcode
      /// @since 33.0
      virtual colorRGB getTextColor(elementID aElementId) = 0;

      /// @brief Gets the line color of a dimension element as RGB.
      /// @details The dimension stores RGB, not a cadwork color id, so the exact color is returned even when it was
      ///          not set from the cadwork palette. After @ref setLineColor with a @ref colorID the result equals the
      ///          RGB of that palette entry.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref colorRGB] The line color, each channel 0..255; {0,0,0} for an invalid or non-dimension id.
      /// @since 33.0
      virtual colorRGB getLineColor(elementID aElementId) = 0;

      /// @brief Queries whether the distances and texts of a dimension element are shifted.
      /// @details Counterpart of @ref shiftDistanceAndTexts.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [bool] True if distances and texts are shifted; false if not, or for an invalid or non-dimension id.
      /// @since 33.0
      virtual bool isDistanceAndTextsShifted(elementID aElementId) = 0;

      /// @brief Sets how the distances of dimension elements are labeled (single distances, sums, or both).
      /// @details Counterpart of @ref getDimensionBaseFormat. Modifies the active document; ids that are unknown or not
      ///          dimensions are skipped silently. No undo entry is created; the display is refreshed when auto display
      ///          refresh is on.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aFormat [@ref DimensionBaseFormat] The format to apply. `None` (the enum's invalid value) or a value
      ///            outside the enum is rejected: no element is changed and one error with code 1 is pushed for
      ///            @ref getLastError.
      /// @par Example:
      /// @code{.cpp}
      /// aFactory.getDimensionController()->setDimensionBaseFormat(lDimensionIds, DimensionBaseFormat::DistanceAndSum);
      /// @endcode
      /// @since 33.0
      virtual void setDimensionBaseFormat(ICwAPI3DElementIDList* aElementIdList, DimensionBaseFormat aFormat) = 0;

      /// @brief Sets the unit in which dimension elements display their distances, e.g. feet-inch for imperial drawings.
      /// @details Counterpart of @ref getUnit. Only the displayed texts change; coordinates and distances stay in mm.
      ///          Modifies the active document; ids that are unknown or not dimensions are skipped silently. No undo
      ///          entry is created; the display is refreshed when auto display refresh is on.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aUnit [@ref dimensionUnit] The unit to apply. `dimensionUnit::invalid` or a value outside the enum is
      ///            rejected: no element is changed and one error with code 1 is pushed for @ref getLastError.
      /// @par Example:
      /// @code{.cpp}
      /// aFactory.getDimensionController()->setUnit(lDimensionIds, dimensionUnit::feetInchFraction); // 1'-3 1/2"
      /// @endcode
      /// @since 33.0
      virtual void setUnit(ICwAPI3DElementIDList* aElementIdList, dimensionUnit aUnit) = 0;

      /// @brief Gets the unit in which a dimension element displays its distances.
      /// @details Counterpart of @ref setUnit.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref dimensionUnit] The displayed unit; `dimensionUnit::invalid` for an invalid or non-dimension id.
      /// @since 33.0
      virtual dimensionUnit getUnit(elementID aElementId) = 0;

      /// @brief Sets the symbol drawn at both ends of the dimension line of dimension elements.
      /// @details Counterpart of @ref getEndSymbol. Modifies the active document; ids that are unknown or not dimensions
      ///          are skipped silently. No undo entry is created; the display is refreshed when auto display refresh
      ///          is on.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aSymbol [@ref dimensionEndSymbol] The end symbol to apply; `none` draws no symbol.
      ///            `dimensionEndSymbol::invalid` or a value outside the enum is rejected: no element is changed and one
      ///            error with code 1 is pushed for @ref getLastError.
      /// @par Example:
      /// @code{.cpp}
      /// aFactory.getDimensionController()->setEndSymbol(lDimensionIds, dimensionEndSymbol::slash);
      /// @endcode
      /// @since 33.0
      virtual void setEndSymbol(ICwAPI3DElementIDList* aElementIdList, dimensionEndSymbol aSymbol) = 0;

      /// @brief Gets the symbol drawn at both ends of the dimension line of a dimension element.
      /// @details Counterpart of @ref setEndSymbol.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref dimensionEndSymbol] The end symbol; `dimensionEndSymbol::invalid` for an invalid or non-dimension
      ///         id.
      /// @since 33.0
      virtual dimensionEndSymbol getEndSymbol(elementID aElementId) = 0;

      /// @brief Sets the size of the end symbol of dimension elements.
      /// @details Counterpart of @ref getEndSymbolSize. Modifies the active document; ids that are unknown or not
      ///          dimensions are skipped silently. No undo entry is created; the display is refreshed when auto display
      ///          refresh is on.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aSize [double] The end-symbol size in mm; 0 is allowed. A negative value (or NaN) is rejected: no
      ///            element is changed and one error with code 1 is pushed for @ref getLastError.
      /// @since 33.0
      virtual void setEndSymbolSize(ICwAPI3DElementIDList* aElementIdList, double aSize) = 0;

      /// @brief Gets the size of the end symbol of a dimension element.
      /// @details Counterpart of @ref setEndSymbolSize.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [double] The end-symbol size in mm; 0.0 for an invalid or non-dimension id.
      /// @since 33.0
      virtual double getEndSymbolSize(elementID aElementId) = 0;

      /// @brief Sets the font of the texts of dimension elements.
      /// @details Counterpart of @ref getTextFont. Modifies the active document; ids that are unknown or not dimensions
      ///          are skipped silently. No undo entry is created; the display is refreshed when auto display refresh
      ///          is on.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aFont [const @ref character*] The font family name, e.g. `L"Arial"`. An empty name or a null
      ///            pointer is rejected: no element is changed and one error with code 1 is pushed for
      ///            @ref getLastError.
      /// @par Example:
      /// @code{.cpp}
      /// aFactory.getDimensionController()->setTextFont(lDimensionIds, L"Arial");
      /// @endcode
      /// @since 33.0
      virtual void setTextFont(ICwAPI3DElementIDList* aElementIdList, const character* aFont) = 0;

      /// @brief Gets the font of the texts of a dimension element.
      /// @details Counterpart of @ref setTextFont. The returned string is owned by the controller.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref ICwAPI3DString*] The font family name; an empty string for an invalid or non-dimension id.
      /// @since 33.0
      virtual ICwAPI3DString* getTextFont(elementID aElementId) = 0;

      /// @brief Sets whether the dimension line of dimension elements is drawn solid or dashed.
      /// @details Counterpart of @ref getDimensionLineType. Modifies the active document; ids that are unknown or not
      ///          dimensions are skipped silently. No undo entry is created; the display is refreshed when auto display
      ///          refresh is on.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aType [@ref dimensionLineType] `solid` or `dashed`. `dimensionLineType::none` (the dimension line
      ///            is always drawn), `dimensionLineType::invalid` or a value outside the enum is rejected: no element
      ///            is changed and one error with code 1 is pushed for @ref getLastError.
      /// @par Example:
      /// @code{.cpp}
      /// aFactory.getDimensionController()->setDimensionLineType(lDimensionIds, dimensionLineType::dashed);
      /// @endcode
      /// @since 33.0
      virtual void setDimensionLineType(ICwAPI3DElementIDList* aElementIdList, dimensionLineType aType) = 0;

      /// @brief Gets how the dimension line of a dimension element is drawn.
      /// @details Counterpart of @ref setDimensionLineType. Reports what is drawn: never `none`.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref dimensionLineType] `solid` or `dashed`; `dimensionLineType::invalid` for an invalid or
      ///         non-dimension id.
      /// @since 33.0
      virtual dimensionLineType getDimensionLineType(elementID aElementId) = 0;

      /// @brief Sets whether the anchor lines of dimension elements are drawn solid, dashed or not at all.
      /// @details Counterpart of @ref getAnchorLineType. The anchor lines connect the dimension line to the measured
      ///          points. Modifies the active document; ids that are unknown or not dimensions are skipped silently. No
      ///          undo entry is created; the display is refreshed when auto display refresh is on.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aType [@ref dimensionLineType] `none` hides the anchor lines, `solid` or `dashed` draws them.
      ///            `dimensionLineType::invalid` or a value outside the enum is rejected: no element is changed and one
      ///            error with code 1 is pushed for @ref getLastError.
      /// @since 33.0
      virtual void setAnchorLineType(ICwAPI3DElementIDList* aElementIdList, dimensionLineType aType) = 0;

      /// @brief Gets how the anchor lines of a dimension element are drawn.
      /// @details Counterpart of @ref setAnchorLineType.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref dimensionLineType] `none` (hidden), `solid` or `dashed`; `dimensionLineType::invalid` for an
      ///         invalid or non-dimension id.
      /// @since 33.0
      virtual dimensionLineType getAnchorLineType(elementID aElementId) = 0;

      /// @brief Sets whether the trace lines of dimension elements are drawn solid, dashed or not at all.
      /// @details Counterpart of @ref getTraceLineType. Modifies the active document; ids that are unknown or not
      ///          dimensions are skipped silently. No undo entry is created; the display is refreshed when auto display
      ///          refresh is on.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aType [@ref dimensionLineType] `none` hides the trace lines, `solid` or `dashed` draws them.
      ///            `dimensionLineType::invalid` or a value outside the enum is rejected: no element is changed and one
      ///            error with code 1 is pushed for @ref getLastError.
      /// @since 33.0
      virtual void setTraceLineType(ICwAPI3DElementIDList* aElementIdList, dimensionLineType aType) = 0;

      /// @brief Gets how the trace lines of a dimension element are drawn.
      /// @details Counterpart of @ref setTraceLineType.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [@ref dimensionLineType] `none` (hidden), `solid` or `dashed`; `dimensionLineType::invalid` for an
      ///         invalid or non-dimension id.
      /// @since 33.0
      virtual dimensionLineType getTraceLineType(elementID aElementId) = 0;

      /// @brief Sets whether the anchors of dimension elements measure their distance from the reference point.
      /// @details Counterpart of @ref isAnchorDistanceFromReferencePoint. The anchors are recomputed at once. Modifies
      ///          the active document; ids that are unknown or not dimensions are skipped silently. No undo entry is
      ///          created; the display is refreshed when auto display refresh is on.
      /// @param[in] aElementIdList [@ref ICwAPI3DElementIDList*] The dimension element id list.
      /// @param[in] aFromReferencePoint [bool] true to measure the anchor distance from the reference point.
      /// @since 33.0
      virtual void setAnchorDistanceFromReferencePoint(ICwAPI3DElementIDList* aElementIdList, bool aFromReferencePoint) = 0;

      /// @brief Gets whether the anchors of a dimension element measure their distance from the reference point.
      /// @details Counterpart of @ref setAnchorDistanceFromReferencePoint.
      /// @param[in] aElementId [@ref elementID] The dimension element id.
      /// @return [bool] true when the anchor distance is measured from the reference point; false otherwise and for an
      ///         invalid or non-dimension id.
      /// @since 33.0
      virtual bool isAnchorDistanceFromReferencePoint(elementID aElementId) = 0;
    };
  }
}
