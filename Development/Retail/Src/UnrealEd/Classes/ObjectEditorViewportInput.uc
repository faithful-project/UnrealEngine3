class ObjectEditorViewportInput extends EditorViewportInput
	transient
	config(Input)
	native;

cpptext
{
	virtual UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar);
}
