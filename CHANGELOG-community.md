# Community build changelog

Community-only changes, one section per release tag. The release workflow
extracts the section matching the tag suffix (for example `community.3`) and
puts it at the top of the GitHub release notes.

## community.3
* Fixed: Windows rectangle capture overlay was zoomed in at display scaling above 100% (150% reproduced); the overlay now uses the logical desktop geometry. ([#966](https://github.com/ksnip/ksnip/issues/966), [#1023](https://github.com/ksnip/ksnip/issues/1023))
* Verified: 100%, 125% and 150% Windows scaling on a 2560x1295 display.
