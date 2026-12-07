.DEFAULT_GOAL := help

.PHONY: help check-env fetch-xnu

help:
	@echo "iDroid-26.2-Lacika development helpers"
	@echo ""
	@echo "  make check-env  Check the current host for basic research tools"
	@echo "  make fetch-xnu  Fetch the upstream Apple XNU source into third_party/xnu"
	@echo ""
	@echo "These helpers do not build XNU or produce a bootable device image."

check-env:
	@bash scripts/check-arm64-env.sh

fetch-xnu:
	@bash scripts/fetch-xnu.sh
