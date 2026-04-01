require('./weapp-adapter');
require('./cminigame_adapter');


const createMyModule = require('./CMiniGame');
createMyModule({
  canvas: canvas,
  instantiateWasm: function(imports, successCallback) {
    WXWebAssembly.instantiate('CMiniGame.wasm', imports).then(result => {
        successCallback(result.instance);
    }).catch(err => {
        console.error('Wasm 实例化失败', err);
    });
    return {};
  }
}).then(instance => {
  console.log("模块加载完成");
});