/* _M_erase of a tree of the C++ library: deletes the nodes below and beside this one. Not the map of the widths of letters,
 * which this version does not have; its twin has this name in the later versions. */
#ifdef VERSION_SCPS_15096
struct TreeNode {
    int color;
    TreeNode *parent, *left, *right;
};
extern "C" void free(void *memory);

extern "C" void LetterWidths_eraseSubtree(void *tree, TreeNode *node)
{
    while (node) {
        LetterWidths_eraseSubtree(tree, node->right);
        TreeNode *left = node->left;
        free(node);
        node = left;
    }
}
#endif
