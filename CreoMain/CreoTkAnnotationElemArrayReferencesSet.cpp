/*====================================================================*\
文件：CreoTkAnnotationElemArrayReferencesSet.cpp
目的：本示例展示了如何使用ProAnnotationelemReferenceAdd()函数，
在单次重新生成之前，向注释元素/注释特征添加单个/多个引用（表面、边）。
	ProAnnotationelemReferenceAdd() 函数在 ProAnnotationElem.h 文件中进行了文档说明。
	在此示例中，我们首先使用曲面收集指令收集曲面，并使用曲线收集指令收集曲线（边），然后将它们添加到注释参考中。
	这些创建的标注引用已添加到ProAnnotationReferenceSet中。
	一个标注特征可以包含多个标注元素。
	对于每个标注元素，都需要创建一个ProAnnotationReferenceSet。
	在当前示例中，我们考虑的是包含单个注释元素的单个注释特性。
	可以将此示例扩展到多个标注特征/元素。
	要运行此示例模型（零件或组件），必须具备带有注释元素的注释功能。

 /*==================================================================*/

#include "stdafx.h"


 /*---------------------- Pro/Toolkit Includes ------------------------*/
#include <ProAnnotationElem.h>
#include <ProArray.h>
#include <ProSrfcollection.h>
#include <ProCrvcollection.h>


/*---------------------- Application Includes ------------------------*/
#include "CreoTkAnnotations/CreoTkAnnotations.h"

static FILE* creotk_examples_annotation_logfile = NULL;
#define CREOTK_EXAMPLES_ANNOTATION_LOG(call)  fprintf (creotk_examples_annotation_logfile,"%s\t\t\t\t\t\t%d\n", call, status);


/*====================================================================*\
函数：CreoTkCurveCollectionReferenceAdd()
目的：创建曲线集合注释参考
\*====================================================================*/
ProError CreoTkCurveCollectionReferenceAdd(ProReference* crv_ref_array, ProAnnotationReference* annotation_reference_curve)
{
	ProError status = PRO_TK_NO_ERROR;
	ProCrvcollinstr crv_coll_instr;
	int refCurveCount = 0, i;

	status = ProArraySizeGet((ProArray*)crv_ref_array, &refCurveCount);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProArraySizeGet");

	if (!refCurveCount)
		return PRO_TK_NO_ERROR;

	/* Create curve collection */
	status = ProCrvcollectionAlloc(&(annotation_reference_curve->object.collection));
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProCrvcollectionAlloc");

	/* Create curve collection instruction and add the curve references */
	status = ProCrvcollinstrAlloc(PRO_CURVCOLL_ADD_ONE_INSTR, &crv_coll_instr);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProCrvcollinstrAlloc");

	for (i = 0; i < refCurveCount; i++)
	{
		/* Adding reference edge as instruction reference */
		status = ProCrvcollinstrReferenceAdd(crv_coll_instr, crv_ref_array[i]);
		CREOTK_EXAMPLES_ANNOTATION_LOG("ProCrvcollinstrReferenceAdd");
	}

	/* Adding instruction to curve collection */
	annotation_reference_curve->type = PRO_ANNOT_REF_CRV_COLLECTION;
	status = ProCrvcollectionInstructionAdd(annotation_reference_curve->object.collection, crv_coll_instr);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProCrvcollectionInstructionAdd");

	return status;
}


/*====================================================================*\
函数：CreoTkSurfaceCollectionReferenceAdd()
目的：创建曲面集合注释参考（单个曲面）
\*====================================================================*/
ProError CreoTkSurfaceCollectionReferenceAdd(ProReference* srf_ref_array, ProAnnotationReference* annotation_reference_surf)
{
	ProError status = PRO_TK_NO_ERROR;
	ProSrfcollinstr srf_coll_instr;
	ProSrfcollref srf_coll_ref;
	int refSurfaceCount = 0, i;

	status = ProArraySizeGet((ProArray*)srf_ref_array, &refSurfaceCount);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProArraySizeGet");

	if (!refSurfaceCount)
		return PRO_TK_NO_ERROR;

	/* Create surface collection instruction */
	status = ProSrfcollectionAlloc(&(annotation_reference_surf->object.collection));
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollectionAlloc");

	/* To add multiple surface references add all the reference surfaces in collection */
	status = ProSrfcollinstrAlloc(PRO_SURFCOLL_SINGLE_SURF, PRO_B_TRUE, &srf_coll_instr);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollinstrAlloc");

	for (i = 0; i < refSurfaceCount; i++)
	{
		/* Add single surface as a reference */
		status = ProSrfcollrefAlloc(PRO_SURFCOLL_REF_SINGLE, srf_ref_array[i], &srf_coll_ref);
		CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollrefAlloc");

		status = ProSrfcollinstrReferenceAdd(srf_coll_instr, srf_coll_ref);
		CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollinstrReferenceAdd");
	}

	annotation_reference_surf->type = PRO_ANNOT_REF_SRF_COLLECTION;
	status = ProSrfcollectionInstructionAdd(annotation_reference_surf->object.collection, srf_coll_instr);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollectionInstructionAdd");

	return status;
}


/*====================================================================*\
函数：CreoTkSurfaceCollectionReferenceAddAllPartSurfaces()
目的：创建零件中所有表面的表面集合注释参考。
\*====================================================================*/
ProError CreoTkSurfaceCollectionReferenceAddAllPartSurfaces(ProReference ref_Part, ProAnnotationReference* annotation_reference_surf)
{
	ProError status = PRO_TK_NO_ERROR;
	ProSrfcollinstr srf_coll_instr;
	ProSrfcollref srf_coll_ref;

	/* Create surface collection instruction */
	status = ProSrfcollectionAlloc(&(annotation_reference_surf->object.collection));
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollectionAlloc");

	/* Create instruction to get all part surfaces */
	status = ProSrfcollinstrAlloc((ProCollectioninstrType)27, PRO_B_TRUE, &srf_coll_instr);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollinstrAlloc");

	/* Add all the surfaces of seed part to reference */
	status = ProSrfcollrefAlloc(PRO_SURFCOLL_REF_SEED, ref_Part, &srf_coll_ref);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollrefAlloc");

	status = ProSrfcollinstrReferenceAdd(srf_coll_instr, srf_coll_ref);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollinstrReferenceAdd");

	annotation_reference_surf->type = PRO_ANNOT_REF_SRF_COLLECTION;
	status = ProSrfcollectionInstructionAdd(annotation_reference_surf->object.collection, srf_coll_instr);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSrfcollectionInstructionAdd");

	return status;
}


/*====================================================================*\
功能：CreoTkAnnotElemArrayReferencesSet 
目的：为注释元素添加注释引用
\*====================================================================*/
ProError CreoTkAnnotElemArrayReferencesSet()
{
	ProError status = PRO_TK_NO_ERROR;
	ProAnnotationElem annotation_element;
	ProAsmcomppath acp_annotation_element;
	ProFeature annot_feature;
	ProSelection sel_annot_feature;
	ProAnnotationElem* array_annotation_elements;
	ProReference ref_element;
	ProType ref_element_type;
	ProReference *crv_ref_array, *srf_ref_array;
	ProAnnotationReferenceSet reference_set;
	ProAnnotationReference annotation_reference_curve, annotation_reference_surf;
	ProSelection* p_sel, *p_ref_sel;
	int n_sel, i, refCurveCount = 0, refSurfaceCount = 0;
	ProLine wDescription_allSurfaces, wDescription_edge, wDescription_Surf;
	ProAnnotationReferenceSet *array_reference_sets;

	creotk_examples_annotation_logfile = fopen("CreoTkExamples_Annotation.log", "w");

	/* Select an annotation element and retrieve also the selection to its annotation feature */
	status = ProSelect("annot_elem", 1, NULL, NULL, NULL, NULL, &p_sel, &n_sel);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSelect");

	/* Convert selection to annotation element */
	status = ProSelectionModelitemGet(p_sel[0], &annotation_element);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSelectionModelitemGet");

	status = ProAnnotationelemFeatureGet(&annotation_element, &annot_feature);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProAnnotationelemFeatureGet");

	status = ProSelectionAsmcomppathGet(p_sel[0], &acp_annotation_element);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSelectionAsmcomppathGet");

	status = ProSelectionAlloc(&acp_annotation_element, &annot_feature, &sel_annot_feature);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSelectionAlloc");

	/* Allocate array of the annotation elements */
	status = ProArrayAlloc(0, sizeof(ProAnnotationElem), 1, (ProArray*)&array_annotation_elements);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProArrayAlloc");

	status = ProArrayObjectAdd((ProArray*)&array_annotation_elements, 0, 1, &annotation_element);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProArrayObjectAdd");

	/* Create the annotation refernce set by allocating Memory */
	status = ProAnnotationreferencesetAlloc(&reference_set);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProAnnotationreferencesetAlloc");

	/* If you select
	Part			 : All the surfaces of Part will be added as reference.
	Surface/Surfaces : All the selected surfacaes will be added as reference.
	Curve/ Curves	 : All the selected curves will be added as reference.
	*/
	status = ProSelect("part,surface,edge", -1, NULL, NULL, NULL, NULL, &p_ref_sel, &n_sel);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProSelect");

	status = ProArrayAlloc(0, sizeof(ProReference), 1, (ProArray*)&crv_ref_array);
	status = ProArrayAlloc(0, sizeof(ProReference), 1, (ProArray*)&srf_ref_array);

	for (i = 0; i < n_sel; i++)
	{
		status = ProSelectionToReference(p_ref_sel[i], &ref_element);
		CREOTK_EXAMPLES_ANNOTATION_LOG("ProSelectionToReference");

		status = ProReferenceTypeGet(ref_element, &ref_element_type);
		CREOTK_EXAMPLES_ANNOTATION_LOG("ProReferenceTypeGet");

		if (PRO_PART == ref_element_type)
		{
			status = CreoTkSurfaceCollectionReferenceAddAllPartSurfaces(ref_element, &annotation_reference_surf);
			CREOTK_EXAMPLES_ANNOTATION_LOG("CreoTkSurfaceCollectionReferenceAddAllPartSurfaces");

			/* Add the reference description */
			ProStringToWstring(wDescription_allSurfaces, "all part surfaces as reference");

			/* Adding the annotation reference of all part surfaces to the annotation reference set */
			status = ProAnnotationreferencesetReferenceAdd(reference_set, &annotation_reference_surf, PRO_B_TRUE, wDescription_allSurfaces, PRO_B_FALSE);
			CREOTK_EXAMPLES_ANNOTATION_LOG("ProAnnotationreferencesetReferenceAdd");

		}
		else if (PRO_EDGE == ref_element_type)
		{
			refCurveCount++;
			status = ProArrayObjectAdd((ProArray*)&crv_ref_array, 0, 1, &ref_element);
			CREOTK_EXAMPLES_ANNOTATION_LOG("ProArrayObjectAdd");
		}
		else if (PRO_SURFACE == ref_element_type)
		{
			refSurfaceCount++;
			status = ProArrayObjectAdd((ProArray*)&srf_ref_array, 0, 1, &ref_element);
			CREOTK_EXAMPLES_ANNOTATION_LOG("ProArrayObjectAdd");
		}
	}

	if (refCurveCount)
	{
		/* Create annotation reference with curve collection */
		status = CreoTkCurveCollectionReferenceAdd(crv_ref_array, &annotation_reference_curve);
		CREOTK_EXAMPLES_ANNOTATION_LOG("CreoTkCurveCollectionReferenceAdd");

		/* Add the reference description */
		ProStringToWstring(wDescription_edge, "edge reference");

		/* Adding the annotation reference of curve collection to the annotation reference set */
		status = ProAnnotationreferencesetReferenceAdd(reference_set, &annotation_reference_curve, PRO_B_TRUE, wDescription_edge, PRO_B_FALSE);
		CREOTK_EXAMPLES_ANNOTATION_LOG("ProAnnotationreferencesetReferenceAdd");
	}

	if (refSurfaceCount)
	{
		/* Create annotation reference with surface collection */
		status = CreoTkSurfaceCollectionReferenceAdd(srf_ref_array, &annotation_reference_surf);
		CREOTK_EXAMPLES_ANNOTATION_LOG("CreoTkSurfaceCollectionReferenceAdd");

		/* Add the reference description */
		ProStringToWstring(wDescription_Surf, "surface reference");

		/* Adding the annotation reference of surface collection to the annotation reference set */
		status = ProAnnotationreferencesetReferenceAdd(reference_set, &annotation_reference_surf, PRO_B_TRUE, wDescription_Surf, PRO_B_FALSE);
		CREOTK_EXAMPLES_ANNOTATION_LOG("ProAnnotationreferencesetReferenceAdd");
	}


	/* Allocate array of surface/edge references */
	status = ProArrayAlloc(0, sizeof(ProAnnotationReferenceSet), 1, (ProArray*)&array_reference_sets);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProArrayAlloc");

	status = ProArrayObjectAdd((ProArray*)&array_reference_sets, 0, 1, &reference_set);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProArrayObjectAdd");

	/* Replace all of the each of the annotation element's user-defined references with the indicated sets */
	status = ProAnnotationelemArrayReferencesSet(sel_annot_feature, array_annotation_elements, PRO_B_TRUE, array_reference_sets);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProAnnotationelemArrayReferencesSet");


	/* Free the allocated memory */
	status = ProArrayFree((ProArray*)&crv_ref_array);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProArrayFree");

	status = ProArrayFree((ProArray*)&srf_ref_array);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProArrayFree");

	/* Frees all memory owned by the annotation reference sets */
	status = ProAnnotationreferencesetProarrayFree(array_reference_sets);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProAnnotationreferencesetProarrayFree");

	status = ProArrayFree((ProArray*)&array_annotation_elements);
	CREOTK_EXAMPLES_ANNOTATION_LOG("ProArrayFree");

	fclose(creotk_examples_annotation_logfile);

	return PRO_TK_NO_ERROR;
}
