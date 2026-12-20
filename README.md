# TheWorld_MapManager_UnitTest

Test nativi portabili per `TheWorld_MapManager`. Il progetto CMake genera un eseguibile standard eseguibile con CTest su Windows e Linux, senza dipendere da MSTest/Visual Studio Test Framework.

Da `TerrainTechDemo`:

```powershell
cmake --build .\build\out\cmake --config Debug --target TheWorld_MapManager_UnitTest
ctest --test-dir .\build\out\cmake -C Debug -R '^TheWorld_MapManager_UnitTest$' --output-on-failure
```

Su Linux:

```bash
cmake --build build/out/cmake-linux --target TheWorld_MapManager_UnitTest
ctest --test-dir build/out/cmake-linux -R '^TheWorld_MapManager_UnitTest$' --output-on-failure
```

L'eseguibile viene generato in `build/x64` con nome `TheWorld_MapManager_UnitTest_d` in Debug e `TheWorld_MapManager_UnitTest` in Release. `TestMethodCreateWD` verifica i calcoli di `WorldDefiner`; i tre test `TestMethodAddAndEraseWD*` modificano dati MapManager e richiedono un database configurato e disposable. Il test usa `TheWorld_MapManager.json` presente nella cartella `native` dell'addon, copiato automaticamente nella directory di build.
