class KismetBindings extends Object
	native
	config(Editor);

struct native KismetKeyBind
{
	var config name Key;
	var config bool bControl;
	var config bool bShift;
	var config name SeqObjClassName;
};

struct native KismetCommentPreset
{
	var config name PresetName;
	var config int BorderWidth;
	var config Color BorderColor;
	var config bool bFilled;
	var config Color FillColor;
};

var config array<config KismetKeyBind> Bindings;
var config array<config KismetCommentPreset> CommentPresets;
