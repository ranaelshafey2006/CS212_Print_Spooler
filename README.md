# CS212_Print_Spooler

## Job BST

Create a `JobBST` instance and pass a complete `PrintJob` to
`insertJob`. It returns `true` when a job is inserted and `false` when
that job ID already exists. A rejected duplicate leaves the stored job
and tree size unchanged.

Use `searchJob(id)` to inspect the stored job. It returns `nullptr` if
the ID is missing. `deleteJob(id)` returns whether a job was removed.
`inorder()` prints jobs in ascending ID order, and `preorder()` prints
each node before its children. `displayJobs()` uses inorder traversal.
`size()` and `isEmpty()` report the tree state.
