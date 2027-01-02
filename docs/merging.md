# Merging

This fork follows the rules of [iocod](https://github.com/mhoangvslev/iocod/blob/main/docs/merging.md), which uses it as a submodule.

## Conditions

1. The Linux and Windows MSVC builds and unit tests pass, with the branch up to date with `master`.
2. The change includes its own test, shown failing before and passing after.
3. The pull request says what iocod needs: the load test and the scoreboard need the game, so they run in iocod, on the pull request that moves the submodule to the new commit.

## These wait for the owner

- New dependencies or licences.
- Changes to CI, to the repository's merge settings or to this rule.
- Merges that bring in upstream history.

## How to merge

Squash, one commit per pull request; a merge of upstream history keeps a merge commit. iocod pins a commit that is on `master`, never one on a branch that may be deleted.

## Tests

`cmake -S . -B build && cmake --build build && ctest --test-dir build`. The tests are in `tests/`.
