class LensFlareEditorOptions extends Object
	native
	config(Editor)
	hidecategories(Object);

var(Options) config LinearColor LFED_BackgroundColor;
var(Options) config LinearColor LFED_Empty_Background;
var(Options) config LinearColor LFED_Source_ElementEd_Background;
var(Options) config LinearColor LFED_Source_Unselected;
var(Options) config LinearColor LFED_Source_Selected;
var(Options) config LinearColor LFED_ElementEd_Background;
var(Options) config LinearColor LFED_Element_Unselected;
var(Options) config LinearColor LFED_Element_Selected;
var(Options) config bool bShowGrid;
var(Options) config Color GridColor_Hi;
var(Options) config Color GridColor_Low;
var(Options) config float GridPerspectiveSize;
var(Options) config string PostProcessChainName;
var(Options) config int ShowPPFlags;
