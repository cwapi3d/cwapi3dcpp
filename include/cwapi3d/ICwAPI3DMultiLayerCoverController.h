/// @file
/// Copyright (C) 2024 cadwork informatik AG
///
/// This file is part of the CwAPI3D module for cadwork 3d.
///
/// @ingroup       CwAPI3D
/// @since         30.0
/// @author        Tobias Nodurft
/// @date          2024-01-24

#pragma once

#include "ICwAPI3DList.h"
#include "ICwAPI3DString.h"

#include <vector>

namespace CwAPI3D
{
  namespace Interfaces
  {
    /// @interface ICwAPI3DMultiLayerCoverController
    class ICwAPI3DMultiLayerCoverController
    {
    public:
      /// @brief Gets all multi layer wall ids.
      /// @return [std::vector<@ref multiLayerSetID>] The multi layer wall ids.
      /// @attention This function is not ABI stable. Use getMultiLayerWallsEx() for ABI stable code.
      /// @par Example:
      /// @code{.cpp}
      ///     std::vector<multiLayerSetID> wallIds = aFactory->getMultiLayerCoverController()->getMultiLayerWalls();
      ///     printf("Found %d multi-layer wall definitions\n", wallIds.size());
      ///
      ///     for (size_t i = 0; i < wallIds.size(); ++i)
      ///     {
      ///         multiLayerSetID wallId = wallIds[i];
      ///         ICwAPI3DString* name = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(wallId);
      ///         wprintf(L"Wall ID: %d, Name: %ls\n", wallId, name->data());
      ///     }
      /// @endcode
      virtual std::vector<multiLayerSetID> getMultiLayerWalls() = 0;

      /// @brief Gets the name for a multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @return [@ref ICwAPI3DString*] The multi layer set name.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     ICwAPI3DString* setName = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(multiLayerSetId);
      ///     wprintf(L"Element uses multi-layer definition: %ls\n", setName->data());
      /// @endcode
      virtual ICwAPI3DString* getMultiLayerSetName(multiLayerSetID aSetId) = 0;

      /// @brief Sets the name for a multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerWall("Default Wall");
      ///     aFactory->getMultiLayerCoverController()->setMultiLayerSetName(multiLayerSetId, "Exterior Wall Type B");
      /// @endcode
      virtual void setMultiLayerSetName(multiLayerSetID aSetId, const character* aSetName) = 0;

      /// @brief Gets the multi layer set id of a cover.
      /// @param[in] aElementId  [@ref elementID] The element id of the cover.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     ICwAPI3DElementIDList* coverIds = element->getCovers();
      ///     for (index i = 0; i < coverIds->count(); ++i)
      ///     {
      ///         elementID coverId = coverIds->at(i);
      ///         multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(coverId);
      ///         ICwAPI3DString* setName = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(multiLayerSetId);
      ///         printf("Cover %d uses wall type: %s\n", coverId, setName->data());
      ///     }
      /// @endcode
      virtual multiLayerSetID getElementMultiLayerSet(elementID aElementId) = 0;

      /// @brief Sets the multi layer set id of a cover.
      /// The cover is resized to the set's thickness: the sum of its layer thicknesses, or the set's
      /// cover thickness when the set has no layers. The reference side stays in place; a thickness
      /// of 0 or less leaves the cover unchanged. Modifies the active document and can be undone.
      /// Visible walls connected to the cover are adapted; hidden ones are not. Each call checks the
      /// cover against every visible cover, so assigning sets to many covers in a loop gets slower as
      /// the model grows. The changed elements are only redrawn while auto display refresh is on.
      /// If the document is not the active window, only the set is assigned and a warning is logged.
      /// Invalid ids or an unknown set do nothing.
      /// @param[in] aElementId  [@ref elementID] The element id of the cover.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     elementID coverId = element->createCover(points, normalVector);
      ///
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerWall(L"Wall Type A");
      ///
      ///     aFactory->getMultiLayerCoverController()->setElementMultiLayerSet(coverId, multiLayerSetId);
      /// @endcode
      virtual void setElementMultiLayerSet(elementID aElementId, multiLayerSetID aSetId) = 0;

      /// @brief Creates a new multi layer wall with given name and default values.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerWall("Exterior Insulated Wall");
      ///     printf("Created new multi-layer wall with ID: %d\n", multiLayerSetId);
      /// @endcode
      virtual multiLayerSetID createMultiLayerWall(const character* aSetName) = 0;

      /// @brief Gets the cover name defined in the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @return [@ref ICwAPI3DString*] The cover name.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     ICwAPI3DString* coverName = aFactory->getMultiLayerCoverController()->getCoverName(multiLayerSetId);
      ///     printf("Cover name: %ls\n", coverName->data());
      /// @endcode
      virtual ICwAPI3DString* getCoverName(multiLayerSetID aSetId) = 0;

      /// @brief Sets the cover name of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aCoverName [const @ref character*] The cover name.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerWall(L"Default Wall");
      ///
      ///     aFactory->getMultiLayerCoverController()->setCoverName(multiLayerSetId, L"Exterior Facade");
      /// @endcode
      virtual void setCoverName(multiLayerSetID aSetId, const character* aCoverName) = 0;

      /// @brief Gets the cover material defined in the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @return [@ref materialID] The cover material.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     materialID materialId = aFactory->getMultiLayerCoverController()->getCoverMaterial(multiLayerSetId);
      ///     ICwAPI3DString* materialName = aFactory.getMaterialController()->getName(materialId);
      ///     printf("Cover uses material: %ls\n", materialName->data());
      /// @endcode
      virtual materialID getCoverMaterial(multiLayerSetID aSetId) = 0;

      /// @brief Sets the cover material of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aCoverMaterial [materialID] The cover material.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerWall(L"Default Wall");
      ///
      ///     materialID materialId = aFactory->getMaterialController()->getMaterialID(L"Cement Board");
      ///
      ///     aFactory->getMultiLayerCoverController()->setCoverMaterial(multiLayerSetId, materialId);
      /// @endcode
      virtual void setCoverMaterial(multiLayerSetID aSetId, materialID aCoverMaterial) = 0;

      /// @brief Gets the cover thickness of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @return [double] The cover thickness.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     double thickness = aFactory->getMultiLayerCoverController()->getCoverThickness(multiLayerSetId);
      ///     printf("Cover thickness: %.2fmm\n", thickness);
      /// @endcode
      virtual double getCoverThickness(multiLayerSetID aSetId) = 0;

      /// @brief Sets the cover thickness of the multi layer set. Only allowed for simple walls (cover without layer).
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aCoverThickness [double] The cover thickness.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerWall(L"Simple Wall");
      ///
      ///     aFactory->getMultiLayerCoverController()->setCoverThickness(multiLayerSetId, 150.0);
      /// @endcode
      virtual void setCoverThickness(multiLayerSetID aSetId, double aCoverThickness) = 0;

      /// @brief Gets the Number of Layers of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @return [uint64_t] The number of layers.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     uint64_t count = aFactory->getMultiLayerCoverController()->getLayerCount(multiLayerSetId);
      ///     printf("Wall has %llu layers\n", count);
      /// @endcode
      virtual uint64_t getLayerCount(multiLayerSetID aSetId) = 0;

      /// @brief Adds a new layer to the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aType [@ref multiLayerType] The type of the layer.
      /// @param[in] aName [const @ref character*] The name of the layer.
      /// @param[in] aMaterialId [@ref materialID] The material id of the layer.
      /// @param[in] aThickness [double] The thickness of the layer.
      /// @par Example:
      /// @code{.cpp}
      ///     materialID materialId1 = aFactory.getMaterialController()->getMaterialID("material_1");
      ///     materialID materialId2 = aFactory.getMaterialController()->getMaterialID("material_2");
      ///
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerWall("MultiLayerWall");
      ///
      ///     double layer1Thickness = 200;
      ///     double layer2Thickness = 15;
      ///
      ///     aFactory->getMultiLayerCoverController()->addLayer(multiLayerSetId, multiLayerType::structure, "Layer1", materialId1, layer1Thickness);
      ///     aFactory->getMultiLayerCoverController()->addLayer(multiLayerSetId, multiLayerType::panel, "Layer2", materialId2, layer2Thickness);
      /// @endcode
      virtual void addLayer(multiLayerSetID aSetId, multiLayerType aType, const character* aName, materialID aMaterialId, double aThickness) = 0;

      /// @brief Gets the name of a layer of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @return [@ref ICwAPI3DString*] The layer name.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     uint64_t layerCount = aFactory->getMultiLayerCoverController()->getLayerCount(multiLayerSetId);
      ///
      ///     for (uint64_t i = 0; i < layerCount; ++i)
      ///     {
      ///         ICwAPI3DString* layerName = aFactory->getMultiLayerCoverController()->getLayerName(multiLayerSetId, i);
      ///         printf("Layer %llu: %s\n", i, layerName->data());
      ///     }
      /// @endcode
      virtual ICwAPI3DString* getLayerName(multiLayerSetID aSetId, uint64_t aLayerIndex) = 0;

      /// @brief Sets the name of a layer of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @param[in] aName [const @ref character*] The name of the layer.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///
      ///     aFactory->getMultiLayerCoverController()->setLayerName(multiLayerSetId, 0, L"Exterior Cladding");
      ///     aFactory->getMultiLayerCoverController()->setLayerName(multiLayerSetId, 1, L"Insulation Layer");
      /// @endcode
      virtual void setLayerName(multiLayerSetID aSetId, uint64_t aLayerIndex, const character* aName) = 0;

      /// @brief Gets the material of a layer of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @return [@ref materialID] The layer material.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     uint64_t layerCount = aFactory->getMultiLayerCoverController()->getLayerCount(multiLayerSetId);
      ///
      ///     for (uint64_t i = 0; i < layerCount; ++i)
      ///     {
      ///         materialID materialId = aFactory->getMultiLayerCoverController()->getLayerMaterial(multiLayerSetId, i);
      ///         ICwAPI3DString* materialName = aFactory.getMaterialController()->getName(materialId);
      ///         printf("Layer %llu material: %s\n", i, materialName->data());
      ///     }
      /// @endcode
      virtual materialID getLayerMaterial(multiLayerSetID aSetId, uint64_t aLayerIndex) = 0;

      /// @brief Sets the material of a layer of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @param[in] aMaterialId [@ref materialID] The material id of the layer.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///
      ///     materialID insulationMaterialId = aFactory->getMaterialController()->getMaterialID(L"Mineral Wool");
      ///
      ///     aFactory->getMultiLayerCoverController()->setLayerMaterial(multiLayerSetId, 1, insulationMaterialId);
      /// @endcode
      virtual void setLayerMaterial(multiLayerSetID aSetId, uint64_t aLayerIndex, materialID aMaterialId) = 0;

      /// @brief Gets the thickness of a layer of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @return [double] The layer thickness.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     uint64_t layerCount = aFactory->getMultiLayerCoverController()->getLayerCount(multiLayerSetId);
      ///     double totalThickness = 0.0;
      ///
      ///     for (uint64_t i = 0; i < layerCount; ++i)
      ///     {
      ///         double thickness = aFactory->getMultiLayerCoverController()->getLayerThickness(multiLayerSetId, i);
      ///         totalThickness += thickness;
      ///         printf("Layer %llu thickness: %.2fmm\n", i, thickness);
      ///     }
      ///
      ///     printf("Total wall thickness: %.2fmm\n", totalThickness);
      /// @endcode
      virtual double getLayerThickness(multiLayerSetID aSetId, uint64_t aLayerIndex) = 0;

      /// @brief Sets the thickness of a layer of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @param[in] aThickness [double] The layer thickness.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///
      ///     aFactory->getMultiLayerCoverController()->setLayerThickness(multiLayerSetId, 0, 25.0);   // Set first layer to 25mm
      ///     aFactory->getMultiLayerCoverController()->setLayerThickness(multiLayerSetId, 1, 120.0);  // Set second layer to 120mm
      /// @endcode
      virtual void setLayerThickness(multiLayerSetID aSetId, uint64_t aLayerIndex, double aThickness) = 0;

      /// @brief Gets the type of a layer of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @return [@ref multiLayerType] The layer type.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     uint64_t layerCount = aFactory->getMultiLayerCoverController()->getLayerCount(multiLayerSetId);
      ///
      ///     for (uint64_t i = 1; i <= layerCount; ++i)
      ///     {
      ///         multiLayerType layerType = aFactory->getMultiLayerCoverController()->getLayerType(multiLayerSetId, i);
      ///         ICwAPI3DString* layerName = aFactory->getMultiLayerCoverController()->getLayerName(multiLayerSetId, i);
      ///
      ///         const character* typeStr = (layerType == multiLayerType::structure) ? L"Structure" : L"your logic...";
      ///         wprintf(L"Layer %llu (%ls): Type = %ls\n", i, layerName->data(), typeStr);
      ///     }
      /// @endcode
      virtual multiLayerType getLayerType(multiLayerSetID aSetId, uint64_t aLayerIndex) = 0;

      /// @brief Sets the type of a layer of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @param[in] aType [multiLayerType] The layer type.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     uint64_t layerCount = aFactory->getMultiLayerCoverController()->getLayerCount(multiLayerSetId);
      ///     uint64_t layerMidPointIdx = layerCount / 2;
      ///
      ///     aFactory->getMultiLayerCoverController()->setLayerType(multiLayerSetId, layerMidPointIdx, multiLayerType::structure);
      /// @endcode
      virtual void setLayerType(multiLayerSetID aSetId, uint64_t aLayerIndex, multiLayerType aType) = 0;

      /// @brief Gets the cover color defined in the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @return [@ref colorID] The cover color.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->getElementMultiLayerSet(elementId);
      ///     colorID colorId = aFactory->getMultiLayerCoverController()->getCoverColor(multiLayerSetId);
      ///     printf("Cover uses color: %lu\n", colorId);
      /// @endcode
      virtual CwAPI3D::colorID getCoverColor(CwAPI3D::multiLayerSetID aSetId) = 0;

      /// @brief Sets the cover color of the multi layer set.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aCoverColor [@ref colorID] The cover color.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerWall(L"Default Wall");
      ///
      ///     aFactory->getMultiLayerCoverController()->setCoverColor(multiLayerSetId, 3);
      /// @endcode todo
      virtual void setCoverColor(CwAPI3D::multiLayerSetID aSetId, CwAPI3D::colorID aCoverColor) = 0;

      /// @brief Gets the multi layer set component type.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @return [@ref multiLayerComponentType] The multi layer set component type.
      virtual multiLayerComponentType::multiLayerComponentType getMultiLayerSetComponentType(multiLayerSetID aSetId) = 0;

      /// @brief Sets the multi layer set component type.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aType [@ref multiLayerComponentType] The multi layer set component type.
      virtual void setMultiLayerSetComponentType(multiLayerSetID aSetId, multiLayerComponentType::multiLayerComponentType aType) = 0;

      /// @brief Gets the layer sub type.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @return [@ref multiLayerSubType] The layer sub type.
      virtual multiLayerSubType::multiLayerSubType getLayerSubType(multiLayerSetID aSetId, uint64_t aLayerIndex) = 0;

      /// @brief Sets the layer sub type.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @param[in] aSubType [@ref multiLayerSubType] The layer sub type.
      virtual void setLayerSubType(multiLayerSetID aSetId, uint64_t aLayerIndex, multiLayerSubType::multiLayerSubType aSubType) = 0;

      /// @brief Gets the layer standard panel guid.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @return [@ref ICwAPI3DString*] The layer standard panel guid.
      virtual ICwAPI3DString* getLayerStandardPanelGuid(multiLayerSetID aSetId, uint64_t aLayerIndex) = 0;

      /// @brief Sets the layer standard panel guid.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @param[in] aGuid [@ref character*] The layer standard panel guid.
      virtual void setLayerStandardPanelGuid(multiLayerSetID aSetId, uint64_t aLayerIndex, const character* aGuid) = 0;

      /// @brief Gets the layer standard beam guid.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @return [@ref ICwAPI3DString*] The layer standard beam guid.
      virtual ICwAPI3DString* getLayerStandardBeamGuid(multiLayerSetID aSetId, uint64_t aLayerIndex) = 0;

      /// @brief Sets the layer standard beam guid.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] The layer index.
      /// @param[in] aGuid [@ref character*] The layer standard beam guid.
      virtual void setLayerStandardBeamGuid(multiLayerSetID aSetId, uint64_t aLayerIndex, const character* aGuid) = 0;

      /// @brief Adds layer by standard element.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aType [@ref multiLayerComponentType] The multi layer set component type.
      /// @param[in] aName [@ref character*] The layer name.
      /// @param[in] aPanelGuid [@ref character*] The layer standard panel guid.
      /// @param[in] aBeamGuid [@ref character*] The layer standard beam guid.
      /// @param[in] aThickness [double] The layer thickness.
      virtual void addLayerByStandardElements(multiLayerSetID aSetId, multiLayerType aType, const character* aName, const character* aPanelGuid, const character* aBeamGuid, double aThickness) = 0;

      /// @brief Gets all framed multi layer floor ids.
      /// @return [std::vector<@ref multiLayerSetID>] The multi layer floor ids.
      /// @par Example:
      /// @code{.cpp}
      ///     std::vector<multiLayerSetID> floorIds = aFactory->getMultiLayerCoverController()->getMultiLayerFramedFloors();
      ///     printf("Found %d multi-layer floor definitions\n", floorIds.size());
      ///
      ///     for (size_t i = 0; i < floorIds.size(); ++i)
      ///     {
      ///         multiLayerSetID floorId = floorIds[i];
      ///         ICwAPI3DString* name = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(floorId);
      ///         wprintf(L"Floor ID: %d, Name: %ls\n", floorId, name->data());
      ///     }
      /// @endcode
      virtual ICwAPI3DMultiLayerSetIDList* getMultiLayerFramedFloors() = 0;

      /// @brief Creates a new multi layer floor with given name and default values.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerFramedFloor("Standard Floor");
      ///     printf("Created new multi-layer floor with ID: %d\n", multiLayerSetId);
      /// @endcode
      virtual multiLayerSetID createMultiLayerFramedFloor(const character* aSetName) = 0;

      /// @brief Gets all multi layer roof ids.
      /// @return [std::vector<@ref multiLayerSetID>] The multi layer roof ids.
      /// @par Example:
      /// @code{.cpp}
      ///     std::vector<multiLayerSetID> roofIds = aFactory->getMultiLayerCoverController()->getMultiLayerFramedRoofs();
      ///     printf("Found %d multi-layer roof definitions\n", roofIds.size());
      ///
      ///     for (size_t i = 0; i < roofIds.size(); ++i)
      ///     {
      ///         multiLayerSetID roofId = roofIds[i];
      ///         ICwAPI3DString* name = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(roofId);
      ///         wprintf(L"Roof ID: %d, Name: %ls\n", roofId, name->data());
      ///     }
      /// @endcode
      virtual ICwAPI3DMultiLayerSetIDList* getMultiLayerFramedRoofs() = 0;

      /// @brief Gets all solid multi layer floor ids.
      /// @return [std::vector<@ref multiLayerSetID>] The multi layer floor ids.
      /// @par Example:
      /// @code{.cpp}
      ///     std::vector<multiLayerSetID> floorIds = aFactory->getMultiLayerCoverController()->getMultiLayerSolidFloors();
      ///     printf("Found %d multi-layer floor definitions\n", floorIds.size());
      ///
      ///     for (size_t i = 0; i < floorIds.size(); ++i)
      ///     {
      ///         multiLayerSetID floorId = floorIds[i];
      ///         ICwAPI3DString* name = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(floorId);
      ///         wprintf(L"Floor ID: %d, Name: %ls\n", floorId, name->data());
      ///     }
      /// @endcode
      virtual ICwAPI3DMultiLayerSetIDList* getMultiLayerSolidFloors() = 0;

      /// @brief Creates a new multi layer solid floor with given name and default values.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerSolidFloor("Standard Solid Floor");
      ///     printf("Created new multi-layer solid floor with ID: %d\n", multiLayerSetId);
      /// @endcode
      virtual multiLayerSetID createMultiLayerSolidFloor(const character* aSetName) = 0;


      /// @brief Creates a new multi layer roof with given name and default values.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerFramedRoof("Pitched Roof");
      ///     printf("Created new multi-layer roof with ID: %d\n", multiLayerSetId);
      /// @endcode
      virtual multiLayerSetID createMultiLayerFramedRoof(const character* aSetName) = 0;

      /// @brief Creates a new multi layer wall with given name and default values.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerFramedWall("Standard Wall");
      ///     printf("Created new multi-layer wall with ID: %d\n", multiLayerSetId);
      /// @endcode
      virtual multiLayerSetID createMultiLayerFramedWall(const character* aSetName) = 0;

      /// @brief Gets all multi layer set ids of all types.
      /// @return [std::vector<@ref multiLayerSetID>] All multi layer set ids.
      /// @par Example:
      /// @code{.cpp}
      ///     std::vector<multiLayerSetID> allIds = aFactory->getMultiLayerCoverController()->getAllMultiLayerTypes();
      ///     printf("Found %d multi-layer definitions in total\n", allIds.size());
      ///
      ///     for (size_t i = 0; i < allIds.size(); ++i)
      ///     {
      ///         multiLayerSetID setId = allIds[i];
      ///         ICwAPI3DString* name = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(setId);
      ///         wprintf(L"Set ID: %d, Name: %ls\n", setId, name->data());
      ///     }
      /// @endcode
      virtual ICwAPI3DMultiLayerSetIDList* getMultiLayerSets() = 0;

      /// @brief Creates a new multi layer set of specified type with given name and default values.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @param[in] aCoverType [@ref multiLayerCoverType::multiLayerCoverType] The cover type.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerByCoverType("Custom Solid Wall", multiLayerCoverType::multiLayerCoverType::SolidWall);
      ///     printf("Created new multi-layer set with ID: %d\n", multiLayerSetId);
      /// @endcode
      virtual multiLayerSetID createMultiLayerByCoverType(const character* aSetName, multiLayer::multiLayerCoverType aCoverType) = 0;

      /// @brief Gets all multi layer set ids of specified cover type.
      /// @param[in] aCoverType [@ref multiLayerCoverType::multiLayerCoverType] The cover type.
      /// @return  [ICwAPI3DMultiLayerSetIDList*] The multi layer set ids.
      /// @par Example:
      /// @code{.cpp}
      ///       ICwAPI3DMultiLayerSetIDList* setIds = aFactory->getMultiLayerCoverController()->getMultiLayerSetsForCoverType(multiLayerCoverType::multiLayerCoverType::SolidWall);
      /// @endcode
      virtual ICwAPI3DMultiLayerSetIDList* getMultiLayerSetsForCoverType(multiLayer::multiLayerCoverType aCoverType) = 0;

      /// @brief Gets all multi layer wall ids.
      /// @return [ICwAPI3DMultiLayerSetIDList*] The multi layer wall ids.
      /// @par Example:
      /// @code{.cpp}
      ///     ICwAPI3DMultiLayerSetIDList* wallIds = aFactory->getMultiLayerCoverController()->getMultiLayerWallsEx();
      ///     printf("Found %d multi-layer wall definitions\n", wallIds->count());
      ///
      ///     for (size_t i = 0; i < wallIds->count(); ++i)
      ///     {
      ///         multiLayerSetID wallId = wallIds->at(i);
      ///         ICwAPI3DString* name = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(wallId);
      ///         wprintf(L"Wall ID: %d, Name: %ls\n", wallId, name->data());
      ///     }
      /// @endcode
      virtual ICwAPI3DMultiLayerSetIDList* getMultiLayerWallsEx() = 0;

      /// @brief Gets all multi layer log wall ids.
      /// @return [ICwAPI3DMultiLayerSetIDList*] The multi layer log wall ids.
      /// @par Example:
      /// @code{.cpp}
      ///     ICwAPI3DMultiLayerSetIDList* logWallIds = aFactory->getMultiLayerCoverController()->getMultiLayerLogWalls();
      ///     printf("Found %d multi-layer log wall definitions\n", logWallIds->count());
      ///
      ///     for (size_t i = 0; i < logWallIds->count(); ++i)
      ///     {
      ///         multiLayerSetID logWallId = logWallIds->at(i);
      ///         ICwAPI3DString* name = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(logWallId);
      ///         wprintf(L"Log Wall ID: %d, Name: %ls\n", logWallId, name->data());
      ///     }
      /// @endcode
      virtual ICwAPI3DMultiLayerSetIDList* getMultiLayerLogWalls() = 0;

      /// @brief Creates a new multi layer log wall with given name and default values.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerLogWall("Standard Log Wall");
      ///     printf("Created new multi-layer log wall with ID: %d\n", multiLayerSetId);
      /// @endcode
      virtual multiLayerSetID createMultiLayerLogWall(const character* aSetName) = 0;

      /// @brief Gets all multi layer solid roof ids.
      /// @return [ICwAPI3DMultiLayerSetIDList*] The multi layer solid roof ids.
      /// @par Example:
      /// @code{.cpp}
      ///     ICwAPI3DMultiLayerSetIDList* solidRoofIds = aFactory->getMultiLayerCoverController()->getMultiLayerSolidRoofs();
      ///     printf("Found %d multi-layer solid roof definitions\n", solidRoofIds->count());
      ///
      ///     for (size_t i = 0; i < solidRoofIds->count(); ++i)
      ///     {
      ///         multiLayerSetID solidRoofId = solidRoofIds->at(i);
      ///         ICwAPI3DString* name = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(solidRoofId);
      ///         wprintf(L"Solid Roof ID: %d, Name: %ls\n", solidRoofId, name->data());
      ///     }
      /// @endcode
      virtual ICwAPI3DMultiLayerSetIDList* getMultiLayerSolidRoofs() = 0;

      /// @brief Creates a new multi layer solid roof with given name and default values.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerSolidRoof("Standard Solid Roof");
      ///     printf("Created new multi-layer solid roof with ID: %d\n", multiLayerSetId);
      /// @endcode
      virtual multiLayerSetID createMultiLayerSolidRoof(const character* aSetName) = 0;

      /// @brief Gets all multi layer solid wall ids.
      /// @return [ICwAPI3DMultiLayerSetIDList*] The multi layer solid wall ids.
      /// @par Example:
      /// @code{.cpp}
      ///     ICwAPI3DMultiLayerSetIDList* solidWallIds = aFactory->getMultiLayerCoverController()->getMultiLayerSolidWalls();
      ///     printf("Found %d multi-layer solid wall definitions\n", solidWallIds->count());
      ///
      ///     for (size_t i = 0; i < solidWallIds->count(); ++i)
      ///     {
      ///         multiLayerSetID solidWallId = solidWallIds->at(i);
      ///         ICwAPI3DString* name = aFactory->getMultiLayerCoverController()->getMultiLayerSetName(solidWallId);
      ///         wprintf(L"Solid Wall ID: %d, Name: %ls\n", solidWallId, name->data());
      ///     }
      /// @endcode
      virtual ICwAPI3DMultiLayerSetIDList* getMultiLayerSolidWalls() = 0;

      /// @brief Creates a new multi layer solid wall with given name and default values.
      /// @param[in] aSetName  [const @ref character*] The multi layer set name.
      /// @return [@ref multiLayerSetID] The multi layer set id.
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerSolidWall("Standard Solid Wall");
      ///     printf("Created new multi-layer solid wall with ID: %d\n", multiLayerSetId);
      /// @endcode
      virtual multiLayerSetID createMultiLayerSolidWall(const character* aSetName) = 0;

      /// @brief Removes one layer from a multi layer set.
      /// @details The layers behind the removed one move up by one index. The cover thickness of the set is
      /// recalculated as the sum of the remaining layer thicknesses (mm); if the last layer is removed it keeps
      /// its previous value. The set is saved and all covers using it are recreated, but their geometric
      /// thickness is not adapted. Does nothing if the set does not exist or the index is out of range.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aLayerIndex [uint64_t] Zero-based index of the layer to remove, must be smaller than getLayerCount().
      /// @since 33.0
      /// @par Example:
      /// @code{.cpp}
      ///     multiLayerSetID multiLayerSetId = aFactory->getMultiLayerCoverController()->createMultiLayerWall("MultiLayerWall");
      ///     aFactory->getMultiLayerCoverController()->addLayer(multiLayerSetId, multiLayerType::structure, "Layer1", materialId, 200.);
      ///     aFactory->getMultiLayerCoverController()->addLayer(multiLayerSetId, multiLayerType::panel, "Layer2", materialId, 15.);
      ///
      ///     // removes "Layer1", "Layer2" is now at index 0
      ///     aFactory->getMultiLayerCoverController()->removeLayer(multiLayerSetId, 0);
      /// @endcode
      virtual void removeLayer(multiLayerSetID aSetId, uint64_t aLayerIndex) = 0;

      /// @brief Removes all layers from a multi layer set.
      /// @details The set itself stays and keeps its previous cover thickness. The set is saved and all covers
      /// using it are recreated. Does nothing if the set does not exist or has no layers.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @since 33.0
      /// @par Example:
      /// @code{.cpp}
      ///     aFactory->getMultiLayerCoverController()->removeAllLayers(multiLayerSetId);
      ///     // getLayerCount(multiLayerSetId) is now 0, new layers can be added with addLayer()
      /// @endcode
      virtual void removeAllLayers(multiLayerSetID aSetId) = 0;

      /// @brief Inserts a layer into a multi layer set at the given position.
      /// @details The layer that was at that position and all following ones move back by one index. The cover
      /// thickness of the set is recalculated as the sum of all layer thicknesses (mm). The set is saved and all
      /// covers using it are recreated, but their geometric thickness is not adapted. Does nothing if the set
      /// does not exist or aThickness is not greater than zero.
      /// @param[in] aSetId [@ref multiLayerSetID] The multi layer set id.
      /// @param[in] aPosition [uint64_t] Zero-based position the new layer receives; values >= getLayerCount() append the layer.
      /// @param[in] aType [@ref multiLayerType] The type of the layer.
      /// @param[in] aName [const @ref character*] The name of the layer.
      /// @param[in] aMaterialId [@ref materialID] The material of the layer.
      /// @param[in] aThickness [double] The thickness of the layer in mm, must be greater than zero.
      /// @since 33.0
      /// @par Example:
      /// @code{.cpp}
      ///     // put an installation layer between "Layer1" (index 0) and "Layer2"
      ///     aFactory->getMultiLayerCoverController()->insertLayer(multiLayerSetId, 1, multiLayerType::structure, "Installation", materialId, 40.);
      /// @endcode
      virtual void insertLayer(multiLayerSetID aSetId, uint64_t aPosition, multiLayerType aType, const character* aName, materialID aMaterialId, double aThickness) = 0;

      /// @brief Removes the multi layer set from an element, which then is a plain element again.
      /// @details The multi layer set itself is not deleted and stays assigned to other elements. The element
      /// is recreated. Does nothing if the element does not exist or has no multi layer set.
      /// @param[in] aElementId [@ref elementID] The element id of the cover.
      /// @since 33.0
      /// @par Example:
      /// @code{.cpp}
      ///     aFactory->getMultiLayerCoverController()->unsetElementMultiLayerSet(coverId);
      ///     // getElementMultiLayerSet(coverId) now returns 0
      /// @endcode
      virtual void unsetElementMultiLayerSet(elementID aElementId) = 0;
    };
  }
}
